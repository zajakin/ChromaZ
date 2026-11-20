cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED APP_VERSION OR APP_VERSION STREQUAL "")
    set(APP_VERSION "1.0.0")
endif()

project(ChromaZ VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_compile_definitions(CHROMAZ_VERSION="${APP_VERSION}")

set(BIONET_FILE "${CMAKE_CURRENT_SOURCE_DIR}/bionetc.txt")
set(BIONET_NEED_DOWNLOAD TRUE)
if(EXISTS "${BIONET_FILE}")
    file(SIZE "${BIONET_FILE}" BIONET_SIZE)
    if(BIONET_SIZE GREATER 0)
        set(BIONET_NEED_DOWNLOAD FALSE)
    endif()
endif()
if(BIONET_NEED_DOWNLOAD)
    message(STATUS "REBASE database not found locally. Downloading link_bionetc...")
    file(DOWNLOAD
        "https://rebase.neb.com/rebase/link_bionetc"
        "${BIONET_FILE}"
        STATUS download_status
        TLS_VERIFY ON
    )
    list(GET download_status 0 status_code)
    list(GET download_status 1 error_msg)
    if(NOT status_code EQUAL 0)
        message(WARNING "Failed to download REBASE database: ${error_msg}. Building with an empty placeholder (restriction sites disabled).")
        # resources.qrc ссылается на bionetc.txt: без файла rcc упадёт, поэтому создаём пустой.
        file(WRITE "${BIONET_FILE}" "")
    else()
        message(STATUS "REBASE database downloaded successfully to ${BIONET_FILE}.")
    endif()
endif()

if(CMAKE_CROSSCOMPILING)
    set(Vulkan_INCLUDE_DIR "" CACHE PATH "" FORCE)
    
    find_program(NATIVE_MOC moc PATHS /usr/lib/qt6/libexec /usr/bin NO_DEFAULT_PATH)
    find_program(NATIVE_UIC uic PATHS /usr/lib/qt6/libexec /usr/bin NO_DEFAULT_PATH)
    find_program(NATIVE_RCC rcc PATHS /usr/lib/qt6/libexec /usr/bin NO_DEFAULT_PATH)

    if(NATIVE_MOC)
        set(CMAKE_AUTOMOC_EXECUTABLE "${NATIVE_MOC}")
    endif()
    if(NATIVE_UIC)
        set(CMAKE_AUTOUIC_EXECUTABLE "${NATIVE_UIC}")
    endif()
    if(NATIVE_RCC)
        set(CMAKE_AUTORCC_EXECUTABLE "${NATIVE_RCC}")
    endif()
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test TextToSpeech PrintSupport)

if(CMAKE_CROSSCOMPILING)
    foreach(qt_target Qt6::Core Qt6::Gui Qt6::Widgets Qt6::TextToSpeech Qt6::PrintSupport)
        if(TARGET ${qt_target})
            get_target_property(target_incs ${qt_target} INTERFACE_INCLUDE_DIRECTORIES)
            if(target_incs)
                list(REMOVE_ITEM target_incs "/usr/include")
                set_target_properties(${qt_target} PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${target_incs}")
            endif()
        endif()
    endforeach()
endif()

find_package(Threads REQUIRED)

add_executable(ChromaZ WIN32
    main.cpp
    mainwindow.cpp
    mainwindow.h
    contigwidget.cpp
    contigwidget.h
    ab1parser.cpp
    ab1parser.h
    seqfeature.cpp
    seqfeature.h
    snapgene.cpp
    variants.cpp
    variants.h
    primers.cpp
    primers.h
    primer3.cpp
    primer3.h
    orfs.cpp
    orfs.h
    seqsearch.cpp
    seqsearch.h
    seqexport.cpp
    seqexport.h
    alignmentengine.cpp
    alignmentengine.h
    alignjob.cpp
    alignjob.h
    alignworker.h
    apppaths.cpp
    apppaths.h
    bowtie2.cpp
    bowtie2.h
    consensus.cpp
    consensus.h
    externaltools.cpp
    externaltools.h
    externaltoolsdialog.cpp
    externaltoolsdialog.h
    heteroplasmy.cpp
    heteroplasmy.h
    heteroplasmydialogs.cpp
    heteroplasmydialogs.h
    geneticcode.cpp
    geneticcode.h
    proteinprops.cpp
    proteinprops.h
    labcalc.cpp
    labcalc.h
    restriction.cpp
    restriction.h
    seqcoords.h
    minimap2.cpp
    minimap2.h
    msa.cpp
    msa.h
    readselect.cpp
    readselect.h
    tmcalc.cpp
    tmcalc.h
    trimming.cpp
    trimming.h
    trimsettingsdialog.cpp
    trimsettingsdialog.h
    differencestab.cpp
    differencestab.h
    primerstab.cpp
    primerstab.h
    primerdesigndialog.cpp
    primerdesigndialog.h
    labcalcdialog.cpp
    labcalcdialog.h
    orfstab.cpp
    orfstab.h
    bookmarkstab.cpp
    bookmarkstab.h
    gelmath.h
    projectio.h
    samalign.cpp
    samalign.h
    uifont.h
    virtualgel.cpp
    virtualgel.h
    minimapwidget.cpp
    minimapwidget.h
    cli.cpp
    cli.h
    resources.qrc
)

if(APPLE)
    set_target_properties(ChromaZ PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "ChromaZ"
        MACOSX_BUNDLE_GUI_IDENTIFIER "net.magisters.chromaz"
        MACOSX_BUNDLE_BUNDLE_VERSION "${APP_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${APP_VERSION}"
    )
endif()

if(WIN32)
    # Значок и сведения о версии в ChromaZ.exe (Проводник, панель задач). Числовая версия ресурса —
    # первые четыре числа из APP_VERSION («1.0-1» → 1,0,1,0).
    enable_language(RC)
    string(REGEX MATCHALL "[0-9]+" RC_VERSION_PARTS "${APP_VERSION}")
    list(APPEND RC_VERSION_PARTS 0 0 0 0)
    list(GET RC_VERSION_PARTS 0 RC_V0)
    list(GET RC_VERSION_PARTS 1 RC_V1)
    list(GET RC_VERSION_PARTS 2 RC_V2)
    list(GET RC_VERSION_PARTS 3 RC_V3)
    set(RC_VERSION_COMMAS "${RC_V0},${RC_V1},${RC_V2},${RC_V3}")
    set(APP_ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/app.ico")
    configure_file(app.rc.in "${CMAKE_CURRENT_BINARY_DIR}/app.rc" @ONLY)
    target_sources(ChromaZ PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/app.rc")

    # cmake --install кладёт ChromaZ.exe и (для MSVC) рантайм Visual C++ в корень каталога установки:
    # установщик и portable-архив должны запускаться без отдельного VC++ Redistributable.
    install(TARGETS ChromaZ RUNTIME DESTINATION ".")
    if(MSVC)
        set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ".")
        include(InstallRequiredSystemLibraries)
    endif()
endif()

target_link_libraries(ChromaZ PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::TextToSpeech Qt6::PrintSupport Threads::Threads)

enable_testing()

add_executable(ChromaZTests
    tests/test_main.cpp
    ab1parser.cpp
    ab1parser.h
    seqfeature.cpp
    seqfeature.h
    snapgene.cpp
    variants.cpp
    variants.h
    primers.cpp
    primers.h
    primer3.cpp
    primer3.h
    orfs.cpp
    orfs.h
    seqsearch.cpp
    seqsearch.h
    seqexport.cpp
    seqexport.h
    cli.cpp
    cli.h
    alignmentengine.cpp
    alignmentengine.h
    alignjob.cpp
    alignjob.h
    apppaths.cpp
    apppaths.h
    bowtie2.cpp
    bowtie2.h
    consensus.cpp
    consensus.h
    externaltools.cpp
    externaltools.h
    heteroplasmy.cpp
    heteroplasmy.h
    geneticcode.cpp
    geneticcode.h
    proteinprops.cpp
    proteinprops.h
    labcalc.cpp
    labcalc.h
    restriction.cpp
    restriction.h
    seqcoords.h
    minimap2.cpp
    minimap2.h
    msa.cpp
    msa.h
    readselect.cpp
    readselect.h
    samalign.cpp
    samalign.h
    tmcalc.cpp
    tmcalc.h
    trimming.cpp
    trimming.h
    gelmath.h
    projectio.h
)

target_link_libraries(ChromaZTests PRIVATE Qt6::Core Qt6::Test Threads::Threads)
add_test(NAME CoreLogicTests COMMAND ChromaZTests)
