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
# Исходники в UTF-8 (эмодзи, названия языков «Русский», «简体中文»): MSVC без /utf-8 читает их в
# кодовой странице системы.
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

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
    phylotree.cpp
    phylotree.h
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
    progresstask.cpp
    progresstask.h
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
    treetab.cpp
    treetab.h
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
    i18n.cpp
    i18n.h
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

# Portable-пакет для Linux (tools/make_linux_portable.sh): программа ищет библиотеки Qt в lib/ рядом с
# собой (RUNPATH $ORIGIN/lib), а не в каталоге установки Qt.
option(CHROMAZ_PORTABLE_LINUX "Linux: look for the Qt libraries in lib/ next to the program (portable package)" OFF)
if(CHROMAZ_PORTABLE_LINUX AND UNIX AND NOT APPLE)
    set_target_properties(ChromaZ PROPERTIES BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "$ORIGIN/lib")
endif()

# ---- Перевод интерфейса (Qt Linguist) ----
# translations/chromaz_<код>.ts → chromaz_<код>.qm в ресурсах :/i18n/ вместе с qtbase_<код>.qm из
# установки Qt (стандартные окна и кнопки). chromaz_en.ts — только формы множественного числа
# английского текста («%n read(s)» → «1 read», «2 reads»). .qm собирает lrelease из Qt; без него — готовые .qm из
# CHROMAZ_PREBUILT_QM_DIR (локальная сборка в образе без инструментов Qt Linguist), иначе — без перевода.
file(GLOB CHROMAZ_TS_FILES "${CMAKE_CURRENT_SOURCE_DIR}/translations/chromaz_*.ts")
set(CHROMAZ_PREBUILT_QM_DIR "" CACHE PATH "Folder with ready chromaz_<lang>.qm files, used when lrelease is not found")
# Сборки релиза (CI): без перевода — ошибка, а не предупреждение.
option(CHROMAZ_REQUIRE_TRANSLATIONS "Fail when a translation cannot be built" OFF)
find_program(CHROMAZ_LRELEASE NAMES lrelease lrelease-qt6
    HINTS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_BINS}" "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_LIBEXECS}")
find_program(CHROMAZ_LUPDATE NAMES lupdate lupdate-qt6
    HINTS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_BINS}" "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_LIBEXECS}")
set(CHROMAZ_I18N_DIR "${CMAKE_CURRENT_BINARY_DIR}/i18n")
file(MAKE_DIRECTORY "${CHROMAZ_I18N_DIR}")
set(CHROMAZ_QM_FILES "")
foreach(ts IN LISTS CHROMAZ_TS_FILES)
    get_filename_component(base "${ts}" NAME_WE)            # chromaz_ru
    string(REPLACE "chromaz_" "" lang "${base}")
    set(qm "${CHROMAZ_I18N_DIR}/${base}.qm")
    if(CHROMAZ_LRELEASE)
        add_custom_command(OUTPUT "${qm}"
            COMMAND "${CHROMAZ_LRELEASE}" "${ts}" -qm "${qm}"   # в журнале сборки — число непереведённых строк
            DEPENDS "${ts}"
            COMMENT "lrelease ${base}.ts"
            VERBATIM)
    elseif(CHROMAZ_PREBUILT_QM_DIR AND EXISTS "${CHROMAZ_PREBUILT_QM_DIR}/${base}.qm")
        configure_file("${CHROMAZ_PREBUILT_QM_DIR}/${base}.qm" "${qm}" COPYONLY)
    elseif(CHROMAZ_REQUIRE_TRANSLATIONS)
        message(FATAL_ERROR "lrelease was not found (Qt Linguist tools, e.g. the qt6-l10n-tools package): ${base}.qm cannot be built")
    else()
        message(WARNING "lrelease was not found and there is no ready ${base}.qm: the ${lang} translation is not built")
        continue()
    endif()
    list(APPEND CHROMAZ_QM_FILES "${qm}")
    if(lang STREQUAL "en")
        continue()   # стандартные окна Qt и так английские
    endif()
    set(qtqm "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_TRANSLATIONS}/qtbase_${lang}.qm")
    if(EXISTS "${qtqm}")
        configure_file("${qtqm}" "${CHROMAZ_I18N_DIR}/qtbase_${lang}.qm" COPYONLY)
        list(APPEND CHROMAZ_QM_FILES "${CHROMAZ_I18N_DIR}/qtbase_${lang}.qm")
    else()
        message(STATUS "qtbase_${lang}.qm was not found in the Qt installation: standard Qt dialogs stay in English")
    endif()
endforeach()
if(CHROMAZ_QM_FILES)
    qt_add_resources(ChromaZ "chromaz_i18n" PREFIX "/i18n" BASE "${CHROMAZ_I18N_DIR}" FILES ${CHROMAZ_QM_FILES})
endif()
# cmake --build build --target update_translations — обновить .ts по исходникам (нужен lupdate);
# chromaz_en.ts — с -pluralonly.
set(CHROMAZ_TS_PLURAL "${CMAKE_CURRENT_SOURCE_DIR}/translations/chromaz_en.ts")
set(CHROMAZ_TS_FULL ${CHROMAZ_TS_FILES})
list(REMOVE_ITEM CHROMAZ_TS_FULL "${CHROMAZ_TS_PLURAL}")
if(CHROMAZ_LUPDATE AND CHROMAZ_TS_FULL)
    add_custom_target(update_translations
        COMMAND "${CHROMAZ_LUPDATE}" -silent -no-obsolete -locations relative "${CMAKE_CURRENT_SOURCE_DIR}" -ts ${CHROMAZ_TS_FULL}
        COMMAND "${CHROMAZ_LUPDATE}" -silent -no-obsolete -locations relative -pluralonly "${CMAKE_CURRENT_SOURCE_DIR}" -ts "${CHROMAZ_TS_PLURAL}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
endif()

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
    phylotree.cpp
    phylotree.h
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
    i18n.cpp
    i18n.h
)

target_link_libraries(ChromaZTests PRIVATE Qt6::Core Qt6::Test Threads::Threads)
add_test(NAME CoreLogicTests COMMAND ChromaZTests)

# Окна (QtWidgets, платформа offscreen): то, что не проверить в ChromaZTests.
add_executable(ChromaZGuiTests
    tests/test_gui.cpp
    progresstask.cpp
    progresstask.h
)
target_link_libraries(ChromaZGuiTests PRIVATE Qt6::Widgets Qt6::Test)
add_test(NAME GuiTests COMMAND ChromaZGuiTests)
set_tests_properties(GuiTests PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
