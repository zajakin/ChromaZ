<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="es">
<context>
    <name>Ab1Parser</name>
    <message>
        <location filename="../ab1parser.cpp" line="+101"/>
        <source>Failed to open SCF file</source>
        <translation>No se pudo abrir el archivo SCF</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Invalid SCF format</source>
        <translation>Formato SCF no válido</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Unsupported SCF sample size</source>
        <translation>Tamaño de muestra SCF no admitido</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Corrupt SCF header</source>
        <translation>Cabecera SCF dañada</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Truncated SCF samples</source>
        <translation>Muestras SCF truncadas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Truncated SCF bases</source>
        <translation>Bases SCF truncadas</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>SCF contains no bases</source>
        <translation>El archivo SCF no contiene bases</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to open file</source>
        <translation>No se pudo abrir el archivo</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Corrupt ABIF directory</source>
        <translation>Directorio ABIF dañado</translation>
    </message>
    <message>
        <location line="+109"/>
        <source>No sequence found in AB1 file</source>
        <translation>No se encontró ninguna secuencia en el archivo AB1</translation>
    </message>
</context>
<context>
    <name>AlignJob</name>
    <message>
        <location filename="../alignjob.cpp" line="+35"/>
        <source>Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), a shorter reference, or fewer threads.</source>
        <translation>No hay memoria suficiente para el alineamiento. Use el algoritmo Wavefront (WFA), Bowtie 2 o minimap2 (necesitan una referencia cargada), una referencia más corta o menos hilos.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location line="+568"/>
        <source>Alignment failed: %1</source>
        <translation>El alineamiento falló: %1</translation>
    </message>
    <message>
        <location line="-533"/>
        <source>The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.</source>
        <translation>El algoritmo %1 necesita aquí unos %2 de memoria para alinear una lectura (referencia de %3 bp, lectura más larga de %4 bp), más que el límite de %5. Use el algoritmo Wavefront (WFA), Bowtie 2 o minimap2 (necesitan una referencia cargada) o una referencia más corta.</translation>
    </message>
    <message>
        <location line="+221"/>
        <source>%1 aligns reads to a reference sequence: load one first (Load Reference).</source>
        <translation>%1 alinea las lecturas con una secuencia de referencia: cargue una primero («Cargar referencia»).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.</source>
        <translation>No se encontró %1. Instálelo (Alineamiento → Programas externos…) o elija otro algoritmo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.</source>
        <translation>minimap2 %1 es demasiado antiguo: se necesita la versión 2.%2 o posterior; actualice minimap2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unknown version)</source>
        <translation>(versión desconocida)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The %1 preset needs minimap2 2.%2 or later (installed: %3).</source>
        <translation>El preajuste %1 necesita minimap2 2.%2 o posterior (instalado: %3).</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>%1 failed.</source>
        <translation>%1 falló.</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>%1: %2 aligned, %3 not aligned</source>
        <translation>%1: %2 alineadas, %3 sin alinear</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n long read(s) clipped at the reference ends</source>
        <translation>
            <numerusform>; %n lectura larga recortada en los extremos de la referencia</numerusform>
            <numerusform>; %n lecturas largas recortadas en los extremos de la referencia</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Alignment failed.</source>
        <translation>El alineamiento falló.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Choosing seed orientation</source>
        <translation>Eligiendo la orientación de la lectura semilla</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>threads limited to %1 to fit the memory budget</source>
        <translation>hilos limitados a %1 para no superar la memoria disponible</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Progressive multiple alignment</source>
        <translation>Alineamiento múltiple progresivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The progressive multiple alignment failed.</source>
        <translation>El alineamiento múltiple progresivo falló.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Aligning reads</source>
        <translation>Alineando lecturas</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Refining consensus (round %1)</source>
        <translation>Refinando el consenso (ronda %1)</translation>
    </message>
    <message numerus="yes">
        <location line="+46"/>
        <source>Contig %1, %n read(s) left: %2</source>
        <translation>
            <numerusform>Contig %1, queda %n lectura: %2</numerusform>
            <numerusform>Contig %1, quedan %n lecturas: %2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BookmarksTab</name>
    <message>
        <location filename="../bookmarkstab.cpp" line="+23"/>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete the selected bookmarks (Delete)</source>
        <translation>Eliminar los marcadores seleccionados (Supr)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Longitud</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>With a user reference a bookmark follows its reference positions after re-alignment; with the automatic contig it stays in its column and may move. Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.</source>
        <translation>Con una referencia propia, un marcador sigue sus posiciones de la referencia tras realinear; con el cóntigo automático se queda en su columna y puede desplazarse. Ctrl+B — poner o quitar, F2 — nota, Ctrl+Alt+→ / ← — siguiente y anterior.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No bookmarks (Ctrl+B sets one on the selection)</source>
        <translation>No hay marcadores (Ctrl+B pone uno en la selección)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n bookmark(s)</source>
        <translation>
            <numerusform>%n marcador</numerusform>
            <numerusform>%n marcadores</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>Bowtie2</name>
    <message>
        <location filename="../bowtie2.cpp" line="+86"/>
        <source>Bowtie 2 was not found (bowtie2-align-s and bowtie2-build-s).</source>
        <translation>No se encontró Bowtie 2 (bowtie2-align-s y bowtie2-build-s).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not create a temporary folder for Bowtie 2: %1</source>
        <translation>No se pudo crear una carpeta temporal para Bowtie 2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2: building index</source>
        <translation>Bowtie 2: construyendo el índice</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bowtie 2: aligning reads</source>
        <translation>Bowtie 2: alineando lecturas</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2 did not write its result (%1).</source>
        <translation>Bowtie 2 no escribió su resultado (%1).</translation>
    </message>
</context>
<context>
    <name>ContigWidget</name>
    <message>
        <location filename="../contigwidget.cpp" line="+101"/>
        <source>sequence is too short</source>
        <translation>la secuencia es demasiado corta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>only unambiguous A/C/G/T bases are supported</source>
        <translation>solo se admiten bases inequívocas A/C/G/T</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>primer concentration is not set</source>
        <translation>no se ha indicado la concentración del cebador</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>salt concentration is not set</source>
        <translation>no se ha indicado la concentración de sal</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unsupported dinucleotide</source>
        <translation>dinucleótido no admitido</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>thermodynamic model is not applicable</source>
        <translation>el modelo termodinámico no es aplicable</translation>
    </message>
    <message>
        <location line="+413"/>
        <source>Restriction Enzymes</source>
        <translation>Enzimas de restricción</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No restriction enzymes loaded in database.</source>
        <translation>No hay enzimas de restricción cargadas en la base de datos.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select Restriction Enzymes to Display</source>
        <translation>Elegir las enzimas de restricción que se muestran</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Filter:</source>
        <translation>🔍 Filtro:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)...</source>
        <translation>Escriba el nombre de la enzima o un alias (p. ej., EcoRI, PsiI, BamHI)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> Count sites in:</source>
        <translation> Contar sitios en:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+3062"/>
        <location line="+1388"/>
        <source>Consensus</source>
        <translation>Consenso</translation>
    </message>
    <message>
        <location line="-4449"/>
        <location line="+4449"/>
        <location line="+552"/>
        <source>Reference</source>
        <translation>Referencia</translation>
    </message>
    <message>
        <location line="-4996"/>
        <source>Enzyme</source>
        <translation>Enzima</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Site</source>
        <translation>Sitio</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites</source>
        <translation>Sitios</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Selected: &lt;b&gt;%1&lt;/b&gt; / %2 enzymes</source>
        <translation>Seleccionadas: &lt;b&gt;%1&lt;/b&gt; / %2 enzimas</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Check All</source>
        <translation>Marcar todas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncheck All</source>
        <translation>Desmarcar todas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Invert</source>
        <translation>Invertir</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Unique cutters</source>
        <translation>Cortan una vez</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Two cutters</source>
        <translation>Cortan dos veces</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Non-cutters</source>
        <translation>No cortan</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Site ≥ 6 bp</source>
        <translation>Sitio ≥ 6 bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)</source>
        <translation>Conservar solo las enzimas marcadas cuyo sitio tiene al menos 6 bases definidas (tras «Cortan una vez»: enzimas de corte único con sitio de 6+)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set:</source>
        <translation>Conjunto:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>— choose a saved set —</source>
        <translation>— elija un conjunto guardado —</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save as...</source>
        <translation>Guardar como...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save Enzyme Set</source>
        <translation>Guardar conjunto de enzimas</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name of the set:</source>
        <translation>Nombre del conjunto:</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Apply</source>
        <translation>Aplicar</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1052"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-422"/>
        <source>selected ORF</source>
        <translation>ORF seleccionado</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Sequence &amp; Protein Properties</source>
        <translation>Propiedades de la secuencia y de la proteína</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Length:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC Content:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT Content:&lt;/b&gt; %3%</source>
        <translation>&lt;b&gt;Longitud:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Contenido de GC:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Contenido de AT:&lt;/b&gt; %3%</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tm, Wallace rule:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); intended for &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC formula:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)&lt;/span&gt;</source>
        <translation>&lt;b&gt;Tm, regla de Wallace:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); para &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, fórmula de GC:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; para ≥ 14 nt)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amount</source>
        <translation>Cantidad</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (oligo sintético)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-fosfato</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-trifosfato (ARN transcrito)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧮 Open in Calculators</source>
        <translation>🧮 Abrir en las calculadoras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)</source>
        <translation>Abrir las calculadoras de laboratorio con esta secuencia (dilución, ligación, ensamblaje, absorbancia…)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>5&apos; end:</source>
        <translation>Extremo 5&apos;:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Not available: the selection has characters other than IUPAC nucleotide codes.</source>
        <translation>No disponible: la selección tiene caracteres que no son códigos de nucleótidos IUPAC.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Molecular weight:&lt;/b&gt; single strand %1 g/mol, double strand %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</source>
        <translation>&lt;b&gt;Peso molecular:&lt;/b&gt; hebra simple %1 g/mol, doble hebra %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (hebra simple, por composición de bases): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)</source>
        <translation>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copias (hebra simple); %3 pmol = %4 copias (doble hebra)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Nucleotide Sequence (with 1-based coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Secuencia de nucleótidos (coordenadas desde 1):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations</source>
        <translation>Tm por vecinos más cercanos (SantaLucia 1998): introduzca las concentraciones de sal y de cebador</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Na⁺ / K⁺ concentration:</source>
        <translation>Concentración de Na⁺ / K⁺:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺ concentration (optional):</source>
        <translation>Concentración de Mg²⁺ (opcional):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer concentration:</source>
        <translation>Concentración de cebador:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate.</source>
        <translation>Introduzca las concentraciones de Na⁺ (o Mg²⁺) y de cebador para calcular.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not available: %1</source>
        <translation>No disponible: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;br&gt;&lt;i&gt;Self-complementary sequence (symmetry correction applied).&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Secuencia autocomplementaria (se aplicó la corrección de simetría).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;br&gt;&lt;i&gt;The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;El modelo de vecinos más cercanos es fiable para oligonucleótidos de hasta unos 60 nt.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Tm (nearest-neighbor): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Monovalent-equivalent cation concentration: %5 mM%6</source>
        <translation>&lt;b&gt;Tm (vecinos más cercanos): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (corregida por sal), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Concentración equivalente de cationes monovalentes: %5 mM%6</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>&lt;b&gt;GC Content Profile&lt;/b&gt; (Sliding window: %1 bp, baseline: 50%):</source>
        <translation>&lt;b&gt;Perfil de contenido de GC&lt;/b&gt; (ventana deslizante: %1 bp, línea base: 50%):</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🧬 Nucleotide Properties</source>
        <translation>🧬 Propiedades de nucleótidos</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Translated Length:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molecular Weight:&lt;/b&gt; %2 Da (~%3 kDa)</source>
        <translation>&lt;b&gt;Longitud traducida:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Peso molecular:&lt;/b&gt; %2 Da (~%3 kDa)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Charge at pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK values, as ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) with all Cys in cystines, %4 with all Cys reduced &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)&lt;/span&gt;</source>
        <translation>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Carga a pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(valores de pK de Bjellqvist, como ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) con todas las Cys en cistinas, %4 con todas las Cys reducidas &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cistina 125; Pace et al. 1995)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;br&gt;&lt;b&gt;Composition:&lt;/b&gt; </source>
        <translation>&lt;br&gt;&lt;b&gt;Composición:&lt;/b&gt; </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Protein Sequence (%1, N- to C-terminus, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Secuencia de la proteína (%1, del extremo N al C, con coordenadas):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Translated Protein Sequence (Frame +1, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Secuencia de la proteína traducida (marco +1, con coordenadas):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Kyte-Doolittle Hydrophobicity Profile&lt;/b&gt; (Window: %1 aa, neutral: 0.0):</source>
        <translation>&lt;b&gt;Perfil de hidrofobicidad de Kyte-Doolittle&lt;/b&gt; (ventana: %1 aa, neutro: 0.0):</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▲ Hydrophobic</source>
        <translation>▲ Hidrófobo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>▼ Hydrophilic</source>
        <translation>▼ Hidrófilo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧪 Protein Properties (%1)</source>
        <translation>🧪 Propiedades de la proteína (%1)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🧪 Protein Properties (Frame +1)</source>
        <translation>🧪 Propiedades de la proteína (marco +1)</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped</source>
        <translation>GenBank: %1 anotaciones de la referencia transferidas; se omitieron %2 cubiertas solo en parte por el consenso</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>GenBank: %1 reference features transferred</source>
        <translation>GenBank: %1 anotaciones de la referencia transferidas</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export GenBank File</source>
        <translation>Exportar archivo GenBank</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GenBank Files (*.gb *.gbk);;All Files (*)</source>
        <translation>Archivos GenBank (*.gb *.gbk);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export GenBank</source>
        <translation>Exportar GenBank</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>No se exportó nada: no hay secuencia consenso o no se pudo escribir el archivo:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print &amp; Export Alignment Report</source>
        <translation>Imprimir y exportar el informe del alineamiento</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Output Target</source>
        <translation>Destino</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as PDF Document (*.pdf)</source>
        <translation>Guardar como documento PDF (*.pdf)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send to System / Physical Printer</source>
        <translation>Enviar a la impresora del sistema / física</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+3799"/>
        <source>Browse...</source>
        <translation>Examinar...</translation>
    </message>
    <message>
        <location line="-3791"/>
        <location line="+82"/>
        <location line="+5"/>
        <source>Export PDF Report</source>
        <translation>Exportar informe PDF</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>PDF Files (*.pdf)</source>
        <translation>Archivos PDF (*.pdf)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Included Content</source>
        <translation>Contenido incluido</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Print chromatogram peak curves (Traces)</source>
        <translation>Imprimir las curvas de los picos del cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print Phred quality bars</source>
        <translation>Imprimir las barras de calidad Phred</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print translated amino acid frames (ORF A &amp;&amp; B)</source>
        <translation>Imprimir los marcos de aminoácidos traducidos (ORF A y B)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Reference sequence</source>
        <translation>Incluir la secuencia de referencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Consensus sequence</source>
        <translation>Incluir la secuencia consenso</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bases per line / block:</source>
        <translation>Bases por línea / bloque:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Full Report (Traces + ORFs)</source>
        <translation>Informe completo (cromatogramas y ORF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequences Only (Compact)</source>
        <translation>Solo secuencias (compacto)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Print / Export</source>
        <translation>Imprimir / exportar</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a file name for the PDF report.</source>
        <translation>Introduzca un nombre de archivo para el informe PDF.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The PDF report could not be written to:
</source>
        <translation>No se pudo escribir el informe PDF en:
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
Check that the folder exists and is writable, and that the file is not open in another program.</source>
        <translation>
Compruebe que la carpeta existe y admite escritura, y que el archivo no está abierto en otro programa.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Export Completed</source>
        <translation>Exportación terminada</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>PDF report successfully generated:
</source>
        <translation>Informe PDF generado:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print</source>
        <translation>Imprimir</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The report could not be sent to the printer.</source>
        <translation>No se pudo enviar el informe a la impresora.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Block %1 (Bases %2 - %3)</source>
        <translation>Bloque %1 (bases %2 - %3)</translation>
    </message>
    <message>
        <location line="+312"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, límite de error %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred &lt; %1</source>
        <translation>Phred &lt; %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quality trimming (%1): %2 of %3 reads trimmed</source>
        <translation>Recorte por calidad (%1): %2 de %3 lecturas recortadas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>; kept whole (would be shorter than %1 bases): %2</source>
        <translation>; se mantienen enteras (quedarían más cortas que %1 bases): %2</translation>
    </message>
    <message>
        <location line="+180"/>
        <source>The file could not be opened for writing: %1</source>
        <translation>No se pudo abrir el archivo para escribir: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The project is too large to save: %1 MB of data, the limit is %2 MB. Remove some reads (for example, those not included in the contig) and try again.</source>
        <translation>El proyecto es demasiado grande para guardarlo: %1 MB de datos, el límite es %2 MB. Elimine algunas lecturas (por ejemplo, las que no están en el cóntigo) e inténtelo de nuevo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The project data could not be compressed within the size limit.</source>
        <translation>No se pudieron comprimir los datos del proyecto dentro del límite de tamaño.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Writing failed: %1</source>
        <translation>Error de escritura: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be saved: %1</source>
        <translation>No se pudo guardar el archivo: %1</translation>
    </message>
    <message>
        <location line="+460"/>
        <source> · PH: %1</source>
        <translation> · PH: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: low Q (%1)</source>
        <translation> · PH: Q baja (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: outside region</source>
        <translation> · PH: fuera de la región</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: no trace</source>
        <translation> · PH: sin cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: not aligned</source>
        <translation> · PH: sin alinear</translation>
    </message>
    <message>
        <location line="+698"/>
        <location line="+4"/>
        <location line="+17"/>
        <source>Virtual Gel</source>
        <translation>Gel virtual</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>There is no consensus sequence yet. Open and align reads first.</source>
        <translation>Todavía no hay secuencia consenso. Abra y alinee lecturas primero.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No restriction enzymes loaded in the database.</source>
        <translation>No hay enzimas de restricción cargadas en la base de datos.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>None of the loaded enzymes cuts the consensus sequence.</source>
        <translation>Ninguna de las enzimas cargadas corta la secuencia consenso.</translation>
    </message>
    <message>
        <location line="+352"/>
        <source>%1 %2 aa%3</source>
        <translation>%1 %2 aa%3</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>, partial</source>
        <translation>, parcial</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⛔ Sequences below not included in contig (Identity &lt; %1%)</source>
        <translation>⛔ Las secuencias de abajo no están en el cóntigo (identidad &lt; %1%)</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>CONTIG (Auto):</source>
        <translation>CÓNTIGO (auto):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>REF (FASTA):</source>
        <translation>REF (FASTA):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>CONSENSUS:</source>
        <translation>CONSENSO:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>FEATURES:</source>
        <translation>ANOTACIONES:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PRIMERS:</source>
        <translation>CEBADORES:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>ORFs (ref):</source>
        <translation>ORF (ref.):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ORFs (cons):</source>
        <translation>ORF (cons.):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ORF %1 %2%3:</source>
        <translation>ORF %1 %2%3:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>not aligned</source>
        <translation>sin alinear</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Not aligned to the reference (placed without gaps at its start)</source>
        <translation>No alineada con la referencia (colocada sin huecos en su inicio)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Identity %1%%2</source>
        <translation>Identidad %1%%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, reverse complement</source>
        <translation>, complemento inverso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not included in the contig</source>
        <translation>No incluida en el cóntigo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 bases beyond the reference end were clipped</source>
        <translation>Se recortaron %1 bases más allá del final de la referencia</translation>
    </message>
    <message>
        <location line="+289"/>
        <source>Copy Selection as Image</source>
        <translation>Copiar la selección como imagen</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is too large to copy as an image at this zoom level.
Zoom out or select fewer columns and try again.</source>
        <translation>La selección es demasiado grande para copiarla como imagen con este zoom.
Aleje la vista o seleccione menos columnas e inténtelo de nuevo.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Select Feature</source>
        <translation>Seleccionar anotación</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Feature Sequence</source>
        <translation>📋 Copiar la secuencia de la anotación</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧪 Translate Feature</source>
        <translation>🧪 Traducir la anotación</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>▭ Select Whole Sequence (Ctrl+A)</source>
        <translation>▭ Seleccionar toda la secuencia (Ctrl+A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Copy Sequence (Ctrl+C)</source>
        <translation>📋 Copiar secuencia (Ctrl+C)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Copiar la selección como imagen</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Exportar la selección como PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Exportar la selección como PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Send to NCBI BLASTp</source>
        <translation>🔍 Enviar a NCBI BLASTp</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔍 Send to NCBI BLASTn</source>
        <translation>🔍 Enviar a NCBI BLASTn</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📊 Sequence &amp;&amp; Protein Properties</source>
        <translation>📊 Propiedades de la secuencia y de la proteína</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Diseñar cebadores...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔊 Read Sequence Aloud</source>
        <translation>🔊 Leer la secuencia en voz alta</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🔇 Stop Reading</source>
        <translation>🔇 Dejar de leer</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🎙 Voice</source>
        <translation>🎙 Voz</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>⏱ Speech Speed</source>
        <translation>⏱ Velocidad de lectura</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (muy lenta)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (lenta)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (normal)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (más rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (muy rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (doble)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 Informe PDF / imprimir...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Exportar GenBank con anotaciones (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>👁 Hide Restriction Sites</source>
        <translation>👁 Ocultar sitios de restricción</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>👁 Show Restriction Sites</source>
        <translation>👁 Mostrar sitios de restricción</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Select Enzymes to Display...</source>
        <translation>⚙ Elegir las enzimas que se muestran...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Gel virtual...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✂️ Trim Vector Primers (M13/T7/SP6)</source>
        <translation>✂️ Recortar cebadores del vector (M13/T7/SP6)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🔄 Revert to Forward Strand</source>
        <translation>🔄 Volver a la hebra directa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔄 Convert to Reverse Complement</source>
        <translation>🔄 Convertir en complemento inverso</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>❌ Delete Track</source>
        <translation>❌ Eliminar pista</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>%1%2%3 (%4 strand), %5 bp</source>
        <translation>%1%2%3 (hebra %4), %5 bp</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>feature %1</source>
        <translation>anotación %1</translation>
    </message>
    <message>
        <location line="+230"/>
        <source>5&apos;-%1-3&apos; (%2 nt)</source>
        <translation>5&apos;-%1-3&apos; (%2 nt)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 %2..%3, %4 strand</source>
        <translation>%1 %2..%3, hebra %4</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exact match</source>
        <translation>Coincidencia exacta</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n mismatch(es)</source>
        <translation>
            <numerusform>%n desapareamiento</numerusform>
            <numerusform>%n desapareamientos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</source>
        <translation>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, cebador %4 nM)</translation>
    </message>
    <message>
        <location line="+114"/>
        <source>ORF %1 on the reference
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 en la referencia
%2..%3 (hebra %4)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ORF %1 on the consensus
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 en el consenso
%2..%3 (hebra %4)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>, partial (no stop codon before the end)</source>
        <translation>, parcial (sin codón de parada antes del final)</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Enter a position, a column (c1234) or a feature name.</source>
        <translation>Introduzca una posición, una columna (c1234) o el nombre de una anotación.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Column %1 is outside the alignment (1–%2).</source>
        <translation>La columna %1 está fuera del alineamiento (1–%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Position %1 is outside the reference (1–%2).</source>
        <translation>La posición %1 está fuera de la referencia (1–%2).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position %1 is outside the consensus (1–%2).</source>
        <translation>La posición %1 está fuera del consenso (1–%2).</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>«%1» is neither a position nor a feature of the reference.</source>
        <translation>«%1» no es una posición ni una anotación de la referencia.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Ref %1..%2</source>
        <translation>Ref %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref %1</source>
        <translation>Ref %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>col %1..%2</source>
        <translation>col %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>col %1</source>
        <translation>col %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bookmark added: %1</source>
        <translation>Marcador añadido: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Bookmark removed: %1</source>
        <translation>Marcador eliminado: %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Select a range (or point at a column) to set a bookmark</source>
        <translation>Seleccione un tramo (o señale una columna) para poner un marcador</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>No bookmark here</source>
        <translation>Aquí no hay ningún marcador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bookmark Note</source>
        <translation>Nota del marcador</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bookmark %1 of %2: %3%4</source>
        <translation>Marcador %1 de %2: %3%4</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+9"/>
        <source>No bookmarks</source>
        <translation>No hay marcadores</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1 of %2 reads have no quality values: Q20 written</source>
        <translation>%1 de %2 lecturas no tienen valores de calidad: se escribió Q20</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>The PDF file could not be opened for writing.</source>
        <translation>No se pudo abrir el archivo PDF para escribir.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The image would be %1 × %2 pixels; select fewer columns or zoom out.</source>
        <translation>La imagen tendría %1 × %2 píxeles; seleccione menos columnas o aleje la vista.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not enough memory for the image.</source>
        <translation>No hay memoria suficiente para la imagen.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The PNG file could not be written.</source>
        <translation>No se pudo escribir el archivo PNG.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+37"/>
        <source>Export Selection as PDF</source>
        <translation>Exportar la selección como PDF</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Export Selection as PNG (300 dpi)</source>
        <translation>Exportar la selección como PNG (300 dpi)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File:</source>
        <translation>Archivo:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the selected read (header rows and this read)</source>
        <translation>Solo la lectura seleccionada (filas de cabecera y esta lectura)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Columns %1–%2</source>
        <translation>Columnas %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No selection: the whole alignment</source>
        <translation>Sin selección: todo el alineamiento</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Export Selection as PNG</source>
        <translation>Exportar la selección como PNG</translation>
    </message>
</context>
<context>
    <name>DifferencesTab</name>
    <message>
        <location filename="../differencestab.cpp" line="+45"/>
        <source>insertion</source>
        <translation>inserción</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletion</source>
        <translation>deleción</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ambiguous</source>
        <translation>ambiguo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no coverage</source>
        <translation>sin cobertura</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hide no-coverage</source>
        <translation>Ocultar sin cobertura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide the regions of the reference that no read covers</source>
        <translation>Ocultar las regiones de la referencia que ninguna lectura cubre</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only in features</source>
        <translation>Solo en anotaciones</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only differences inside the annotated features of the reference</source>
        <translation>Mostrar solo las diferencias dentro de las anotaciones de la referencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export TSV...</source>
        <translation>Exportar TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the selected rows (or all shown rows) as tab-separated text</source>
        <translation>Copiar las filas seleccionadas (o todas las mostradas) como texto separado por tabulaciones</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Load a reference sequence (🎯 Load Reference Sequence) to see where the consensus differs from it: substitutions, insertions, deletions, ambiguous bases and regions without reads.</source>
        <translation>Cargue una secuencia de referencia (🎯 Cargar referencia...) para ver dónde difiere de ella el consenso: sustituciones, inserciones, deleciones, bases ambiguas y regiones sin lecturas.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref</source>
        <translation>Ref</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>Consenso</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Depth</source>
        <translation>Profundidad</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support +</source>
        <translation>Apoyo +</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support −</source>
        <translation>Apoyo −</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Q media</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cons Q</source>
        <translation>Q cons.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Feature</source>
        <translation>Anotación</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Effect</source>
        <translation>Efecto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in forward orientation that show the consensus allele</source>
        <translation>Lecturas en orientación directa que muestran el alelo del consenso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in reverse orientation that show the consensus allele</source>
        <translation>Lecturas en orientación inversa que muestran el alelo del consenso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mean Phred quality of these bases (deletion: of the neighbouring bases)</source>
        <translation>Calidad Phred media de estas bases (deleción: de las bases vecinas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus quality (the weight of the call minus its strongest rival)</source>
        <translation>Calidad del consenso (peso de la base elegida menos el de su rival más fuerte)</translation>
    </message>
    <message numerus="yes">
        <location line="+35"/>
        <source>%n difference(s)</source>
        <translation>
            <numerusform>%n diferencia</numerusform>
            <numerusform>%n diferencias</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n uncovered region(s)</source>
        <translation>
            <numerusform>, %n región sin cobertura</numerusform>
            <numerusform>, %n regiones sin cobertura</numerusform>
        </translation>
    </message>
    <message>
        <location line="+53"/>
        <source> · %1 shown</source>
        <translation> · %1 mostradas</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+2"/>
        <source>Export Differences</source>
        <translation>Exportar diferencias</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>No se pudo escribir el archivo:
%1</translation>
    </message>
</context>
<context>
    <name>ExternalTools</name>
    <message>
        <location filename="../externaltools.cpp" line="+33"/>
        <source>bowtie2-align-s and bowtie2-build-s</source>
        <translation>bowtie2-align-s y bowtie2-build-s</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>primer3_core and its primer3_config folder</source>
        <translation>primer3_core y su carpeta primer3_config</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>version 2.%1 or later is needed — update minimap2</source>
        <translation>se necesita la versión 2.%1 o posterior; actualice minimap2</translation>
    </message>
    <message>
        <location line="+171"/>
        <location line="+22"/>
        <source>Could not read %1: %2</source>
        <translation>No se pudo leer %1: %2</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Could not read %1</source>
        <translation>No se pudo leer %1</translation>
    </message>
    <message>
        <location line="-146"/>
        <source>Could not replace %1 (is the program running?)</source>
        <translation>No se pudo reemplazar %1 (¿está en ejecución el programa?)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not copy %1 to %2</source>
        <translation>No se pudo copiar %1 en %2</translation>
    </message>
    <message>
        <location line="+162"/>
        <source>The downloaded archive does not contain %1.</source>
        <translation>El archivo descargado no contiene %1.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The downloaded archive does not contain the folder %1.</source>
        <translation>El archivo descargado no contiene la carpeta %1.</translation>
    </message>
    <message>
        <location line="-177"/>
        <source>Could not create %1</source>
        <translation>No se pudo crear %1</translation>
    </message>
    <message>
        <location line="+196"/>
        <source>No download is available for %1.</source>
        <translation>No hay descarga disponible para %1.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only https downloads are allowed.</source>
        <translation>Solo se permiten descargas por https.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data folder of ChromaZ is not available.</source>
        <translation>La carpeta de datos de ChromaZ no está disponible.</translation>
    </message>
    <message>
        <location line="-45"/>
        <location line="+50"/>
        <source>Could not create a temporary folder: %1</source>
        <translation>No se pudo crear una carpeta temporal: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Downloading %1 %2…</source>
        <translation>Descargando %1 %2…</translation>
    </message>
    <message>
        <location line="-185"/>
        <source>The download failed. Check the internet connection.
%1</source>
        <translation>La descarga falló. Compruebe la conexión a Internet.
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). Download the package in a browser from %1 instead, unpack it and choose its folder with Browse.</source>
        <translation>La descarga necesita curl.exe y tar.exe de Windows (Windows 10 versión 1803 o posterior). Descargue el paquete en un navegador desde %1, descomprímalo y elija su carpeta con «Examinar».</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The download needs the curl and tar programs of the system. Install them, or download the package in a browser from %1, unpack it and choose its folder with Browse.</source>
        <translation>La descarga necesita los programas del sistema curl y tar. Instálelos o descargue el paquete en un navegador desde %1, descomprímalo y elija su carpeta con «Examinar».</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>The list of plugins could not be read: %1</source>
        <translation>No se pudo leer la lista de complementos: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>unknown format — a newer version of ChromaZ is needed</source>
        <translation>formato desconocido: se necesita una versión más reciente de ChromaZ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bad release name</source>
        <translation>nombre de versión no válido</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>no %1 package for this system</source>
        <translation>no hay paquete de %1 para este sistema</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>bad entry for %1</source>
        <translation>entrada no válida para %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not in the list</source>
        <translation>%1 no está en la lista</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Checking the downloaded file…</source>
        <translation>Comprobando el archivo descargado…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). Nothing was installed.</source>
        <translation>El archivo descargado está dañado o no es el esperado (SHA-256 %1 en lugar de %2). No se instaló nada.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unpacking…</source>
        <translation>Descomprimiendo…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not create a temporary folder.</source>
        <translation>No se pudo crear una carpeta temporal.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not unpack the archive.
%1</source>
        <translation>No se pudo descomprimir el archivo.
%1</translation>
    </message>
</context>
<context>
    <name>ExternalToolsDialog</name>
    <message>
        <location filename="../externaltoolsdialog.cpp" line="+21"/>
        <location line="+130"/>
        <source>External Tools</source>
        <translation>Programas externos</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>ChromaZ can run these programs, but does not include them: they are separate third-party software under their own licences.</source>
        <translation>ChromaZ puede ejecutar estos programas, pero no los incluye: son programas independientes de terceros con sus propias licencias.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;home page&lt;/a&gt;&lt;/small&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;sitio web&lt;/a&gt;&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Reset</source>
        <translation>Restablecer</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Examinar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder that contains %1</source>
        <translation>Elegir la carpeta que contiene: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the chosen folder and search the usual places again</source>
        <translation>Olvidar la carpeta elegida y volver a buscar en los lugares habituales</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the ChromaZ data folder. Or choose the folder that contains %1 with Browse.</source>
        <translation>Compilado por el proyecto ChromaZ-plugins a partir de las fuentes sin modificar y descomprimido en la carpeta de datos de ChromaZ. O elija con «Examinar» la carpeta que contiene %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Compilado por el proyecto ChromaZ-plugins a partir de las fuentes sin modificar. O instálelo con Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>⬇ Download %1...</source>
        <translation>⬇ Descargar %1...</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalar con Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Compilado por el proyecto ChromaZ-plugins a partir de las fuentes sin modificar. O instálelo con el gestor de paquetes: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalar con el gestor de paquetes: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Download the %1 plugin for this system from the ChromaZ-plugins project and unpack it into
%2</source>
        <translation>Descargar el complemento %1 para este sistema del proyecto ChromaZ-plugins y descomprimirlo en
%2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1 is needed for the selected alignment algorithm.&lt;/b&gt;</source>
        <translation>&lt;b&gt;%1 es necesario para el algoritmo de alineamiento elegido.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Version %1: %2&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Versión %1: %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unknown</source>
        <translation>desconocida</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Installed%1&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Instalado%1&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> — version %1</source>
        <translation> — versión %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Not found&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#c62828&quot;&gt;✖ No encontrado&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 not found</source>
        <translation>No se encontró %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Folder with %1</source>
        <translation>Carpeta con %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 not found in %2.</source>
        <translation>No se encontró %1 en %2.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Download %1</source>
        <translation>Descargar %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Downloading %1…</source>
        <translation>Descargando %1…</translation>
    </message>
    <message>
        <location line="-66"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Cancelling…</source>
        <translation>Cancelando…</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Looking for the latest %1 plugin…</source>
        <translation>Buscando el complemento %1 más reciente…</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Download %1 %2 (%3 MB)?</source>
        <translation>¿Descargar %1 %2 (%3 MB)?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From
%1

%2 is third-party software, not part of ChromaZ, licensed under %3. This build was made by the ChromaZ-plugins project from the unmodified sources, which are published in the same release. It will be put into
%4</source>
        <translation>Desde
%1

%2 es software de terceros, no forma parte de ChromaZ y tiene la licencia %3. Esta compilación la hizo el proyecto ChromaZ-plugins a partir de las fuentes sin modificar, publicadas en la misma versión. Se colocará en
%4</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>%1 %2 is installed in
%3</source>
        <translation>%1 %2 está instalado en
%3</translation>
    </message>
</context>
<context>
    <name>GelWidget</name>
    <message>
        <location filename="../virtualgel.cpp" line="+72"/>
        <source>Ladder</source>
        <translation>Marcador de tamaño</translation>
    </message>
</context>
<context>
    <name>LabCalcDialog</name>
    <message>
        <location filename="../labcalcdialog.cpp" line="+80"/>
        <source>Lab Calculators</source>
        <translation>Calculadoras de laboratorio</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Sequence (optional): without it the mass is estimated from the length</source>
        <translation>Secuencia (opcional): sin ella, la masa se estima a partir de la longitud</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sequence:</source>
        <translation>Secuencia:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Used when no sequence is entered</source>
        <translation>Se usa cuando no se introduce ninguna secuencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Length:</source>
        <translation>Longitud:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Single-stranded DNA</source>
        <translation>ADN monocatenario</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Double-stranded DNA</source>
        <translation>ADN bicatenario</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Single-stranded RNA</source>
        <translation>ARN monocatenario</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecule:</source>
        <translation>Molécula:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (oligo sintético)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-fosfato</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-trifosfato (ARN transcrito)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only with a sequence; the estimate from the length assumes 5&apos;-phosphates</source>
        <translation>Solo con secuencia; la estimación por longitud supone extremos 5&apos;-fosfato</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5&apos; end:</source>
        <translation>Extremo 5&apos;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ε260 by base composition (single strands)</source>
        <translation>ε260 por composición de bases (hebras simples)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>38 µg per OD (ssDNA; Cavaluzzi &amp; Borer 2004)</source>
        <translation>38 µg por OD (ADNmc; Cavaluzzi &amp; Borer 2004)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)</source>
        <translation>Promedio: 50 / 33 / 40 µg por OD (ADNbc / ADNmc / ARN)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ε260 from the spec sheet</source>
        <translation>ε260 de la hoja de especificaciones</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ε260 from the oligonucleotide&apos;s spec sheet (nearest-neighbour values are not calculated here)</source>
        <translation>ε260 de la hoja de especificaciones del oligonucleótido (aquí no se calculan valores por vecinos más cercanos)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ε260 from the spec sheet:</source>
        <translation>ε260 de la hoja de especificaciones:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>copies</source>
        <translation>copias</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert:</source>
        <translation>Convertir:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with 7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.</source>
        <translation>Masa: masas medias de los nucleósidos monofosfato (como en Biopython y en la tabla de Thermo Fisher «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-trifosfato: + 2·79.9799; doble hebra = ambas hebras; bases ambiguas — la media. Por longitud: ADNmc 308.95·N + 18.02, ADNbc 617.89·N + 36.03, ARN 321.44·N + 18.02. ε260 por composición (ATDBio): ADN (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, ARN con 7.2·C y 9.9·U. 1 OD = 10⁶/ε nmol; copias = ng·10⁻⁹·6.02214076·10²³ / M.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Amount &amp;&amp; Copies</source>
        <translation>Cantidad y copias</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Insert : vector molar ratio</source>
        <translation>Relación molar inserto : vector</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+30"/>
        <source>Vector:</source>
        <translation>Vector:</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Vector length:</source>
        <translation>Longitud del vector:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Insert length:</source>
        <translation>Longitud del inserto:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+28"/>
        <source>Insert : vector:</source>
        <translation>Inserto : vector:</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>ng insert = ng vector · (insert length / vector length) · (insert : vector). Use the amounts recommended for your ligase kit.</source>
        <translation>ng de inserto = ng de vector · (longitud del inserto / longitud del vector) · (inserto : vector). Use las cantidades recomendadas para su kit de ligasa.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ligation</source>
        <translation>Ligación</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fragment</source>
        <translation>Fragmento</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (bp)</source>
        <translation>Longitud (bp)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ng/µl</source>
        <translation>ng/µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+415"/>
        <source>Vector</source>
        <translation>Vector</translation>
    </message>
    <message>
        <location line="-415"/>
        <source>pmol/µl</source>
        <translation>pmol/µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>pmol</source>
        <translation>pmol</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Volume (µl)</source>
        <translation>Volumen (µl)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add Fragment</source>
        <translation>Añadir fragmento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the ratio. The defaults are editable numbers, not the recommendations of a particular kit.</source>
        <translation>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); cada inserto recibe la cantidad de vector × la relación. Los valores predeterminados son números editables, no recomendaciones de un kit concreto.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+395"/>
        <source>Insert %1</source>
        <translation>Inserto %1</translation>
    </message>
    <message>
        <location line="-388"/>
        <source>Assembly</source>
        <translation>Ensamblaje</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>dsDNA (50 µg/ml per A260)</source>
        <translation>ADNbc (50 µg/ml por A260)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>RNA (40)</source>
        <translation>ARN (40)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ssDNA (33)</source>
        <translation>ADNmc (33)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>Otro</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33</source>
        <translation>La tabla de referencia de Thermo Fisher da 37 para ADNmc; el software NanoDrop usa 33</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Dilution factor:</source>
        <translation>Factor de dilución:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nucleic acid:</source>
        <translation>Ácido nucleico:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Factor:</source>
        <translation>Factor:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, ≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.</source>
        <translation>Concentración = A260 · factor · dilución (paso de 1 cm). Pureza: 260/280 ≈ 1.8 — ADN puro, ≈ 2.0 — ARN; 260/230 suele ser 2.0–2.2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Absorbance</source>
        <translation>Absorbancia</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>C1 (stock)</source>
        <translation>C1 (madre)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V1 (stock volume)</source>
        <translation>V1 (volumen de solución madre)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>C2 (final)</source>
        <translation>C2 (final)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V2 (final volume)</source>
        <translation>V2 (volumen final)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Calculate:</source>
        <translation>Calcular:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.</source>
        <translation>C1·V1 = C2·V2: C1 y C2 en las mismas unidades, V1 y V2 en las mismas unidades.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Concentration:</source>
        <translation>Concentración:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume:</source>
        <translation>Volumen:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight:</source>
        <translation>Peso molecular:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).</source>
        <translation>Masa que pesar: g = M (mol/l) · V (l) · MW (g/mol).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dilution &amp;&amp; Molarity</source>
        <translation>Dilución y molaridad</translation>
    </message>
    <message>
        <location line="+7"/>
        <source> cells/ml per OD</source>
        <translation> células/ml por OD</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cells per OD600:</source>
        <translation>Células por OD600:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E. coli: about 8·10⁸ cells/ml at OD600 = 1. The factor is approximate and depends on the spectrophotometer and the strain: calibrate it with plate counts.</source>
        <translation>E. coli: unas 8·10⁸ células/ml a OD600 = 1. El factor es aproximado y depende del espectrofotómetro y de la cepa: calíbrelo con recuentos en placa.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>📋 Copy Results</source>
        <translation>📋 Copiar resultados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the results of this tab as tab-separated text</source>
        <translation>Copiar los resultados de esta pestaña como texto separado por tabulaciones</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The sequence has characters that are not IUPAC nucleotide codes.</source>
        <translation>La secuencia tiene caracteres que no son códigos de nucleótidos IUPAC.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length (from the sequence)</source>
        <translation>Longitud (según la secuencia)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Longitud</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight</source>
        <translation>Peso molecular</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> (estimate)</source>
        <translation> (estimación)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ε260 by composition needs the sequence of a single strand; choose another OD260 method.</source>
        <translation>ε260 por composición necesita la secuencia de una hebra simple; elija otro método de OD260.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>38 µg per OD applies to single-stranded DNA.</source>
        <translation>38 µg por OD se aplica al ADN monocatenario.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter ε260 from the spec sheet.</source>
        <translation>Introduzca ε260 de la hoja de especificaciones.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>For 100 µM, per OD260</source>
        <translation>Para 100 µM, por OD260</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Mass</source>
        <translation>Masa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Amount</source>
        <translation>Cantidad</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copies (molecules)</source>
        <translation>Copias (moléculas)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Insert needed</source>
        <translation>Inserto necesario</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vector : insert by mass</source>
        <translation>Vector : inserto en masa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1 ng : %2 ng</source>
        <translation>%1 ng : %2 ng</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+5"/>
        <source>%1 pmol in %2 µl</source>
        <translation>%1 pmol en %2 µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Total</source>
        <translation>Total</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark exactly one fragment as the vector.</source>
        <translation>Marque exactamente un fragmento como vector.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Concentration</source>
        <translation>Concentración</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (≈ 1.8 pure DNA, ≈ 2.0 RNA)</source>
        <translation>  (≈ 1.8 ADN puro, ≈ 2.0 ARN)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (usually 2.0–2.2)</source>
        <translation>  (suele ser 2.0–2.2)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fill in the other three values (the divisor must not be 0).</source>
        <translation>Rellene los otros tres valores (el divisor no debe ser 0).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Weigh</source>
        <translation>Pesar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cells</source>
        <translation>Células</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> per ml</source>
        <translation> por ml</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../alignjob.cpp" line="-585"/>
        <location filename="../mainwindow.cpp" line="+79"/>
        <source>Overlap (CAP3-style)</source>
        <translation>Solapamiento (como CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Gotoh (Affine)</source>
        <translation>Gotoh (afín)</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../mainwindow.cpp" line="+3"/>
        <source>Seed &amp; Extend (BLAST-like)</source>
        <translation>Semilla y extensión (como BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Banded DP</source>
        <translation>DP en banda</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../mainwindow.cpp" line="+2"/>
        <source>Clustal-style</source>
        <translation>Como Clustal</translation>
    </message>
    <message>
        <location filename="../mainwindow.cpp" line="-7"/>
        <source>Overlap (CAP3-style, Sanger default)</source>
        <translation>Solapamiento (como CAP3, predeterminado para Sanger)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Affine-Gap Block (Gotoh)</source>
        <translation>Bloques con huecos afines (Gotoh)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needleman-Wunsch (Global)</source>
        <translation>Needleman-Wunsch (global)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Needleman-Wunsch</source>
        <translation>Needleman-Wunsch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smith-Waterman (Local)</source>
        <translation>Smith-Waterman (local)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Smith-Waterman</source>
        <translation>Smith-Waterman</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Seed &amp;&amp; Extend (BLAST-like)</source>
        <translation>Semilla y extensión (como BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Banded DP (Global)</source>
        <translation>DP en banda (global)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>Wavefront (WFA)</source>
        <translation>Wavefront (WFA)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Internal Clustal-style</source>
        <translation>Interno, como Clustal</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>Bowtie 2 (reference)</source>
        <translation>Bowtie 2 (referencia)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>minimap2 (reference)</source>
        <translation>minimap2 (referencia)</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>from %1</source>
        <translation>de %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+1624"/>
        <source>ChromaZ — Sanger Alignment &amp; Contig Editor</source>
        <translation>ChromaZ — alineamiento Sanger y editor de cóntigos</translation>
    </message>
    <message>
        <location line="-1594"/>
        <source>Match %1 of %2</source>
        <translation>Coincidencia %1 de %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>Sin coincidencias</translation>
    </message>
    <message>
        <location line="+38"/>
        <location line="+1740"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-1733"/>
        <source>Aligning…</source>
        <translation>Alineando…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment cancelled</source>
        <translation>Alineamiento cancelado</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> · alignment cancelled</source>
        <translation> · alineamiento cancelado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · alignment complete</source>
        <translation> · alineamiento terminado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment complete</source>
        <translation>Alineamiento terminado</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Alignment complete: </source>
        <translation>Alineamiento terminado: </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Alignment failed</source>
        <translation>El alineamiento falló</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment</source>
        <translation>Alineamiento</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Session autosaved</source>
        <translation>Sesión guardada automáticamente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Autosave failed: </source>
        <translation>Falló el guardado automático: </translation>
    </message>
    <message>
        <location line="+282"/>
        <source>📂 Open Sequencing Files...</source>
        <translation>📂 Abrir archivos...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Load Reference Sequence...</source>
        <translation>🎯 Cargar referencia...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT</source>
        <translation>Usar una secuencia de referencia propia de FASTA/GenBank/SnapGene/TXT</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🗑 Clear Workspace</source>
        <translation>🗑 Vaciar todo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all loaded tracks and sequences, reset workspace</source>
        <translation>Quitar todas las pistas y secuencias cargadas y restablecer el área de trabajo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📁 Open Project (.ChromaZ)...</source>
        <translation>📁 Abrir proyecto (.ChromaZ)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project (.ChromaZ)</source>
        <translation>💾 Guardar proyecto (.ChromaZ)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Consensus FASTA...</source>
        <translation>📄 Exportar consenso FASTA...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export Consensus FASTA</source>
        <translation>Exportar consenso FASTA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export FASTA</source>
        <translation>Exportar FASTA</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1675"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>No se exportó nada: no hay secuencia consenso o no se pudo escribir el archivo:
</translation>
    </message>
    <message>
        <location line="-1672"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Exportar GenBank con anotaciones (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖼 Export View PNG...</source>
        <translation>🖼 Exportar vista PNG...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View Image</source>
        <translation>Exportar imagen de la vista</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View PNG</source>
        <translation>Exportar vista PNG</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The view could not be exported (the image may be too large — zoom out and try again):
</source>
        <translation>No se pudo exportar la vista (la imagen puede ser demasiado grande: aleje la vista e inténtelo de nuevo):
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧬 Export Aligned Reads (gapped FASTA)...</source>
        <translation>🧬 Exportar lecturas alineadas (FASTA con huecos)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTA)...</source>
        <translation>📄 Exportar lecturas (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTQ)...</source>
        <translation>📄 Exportar lecturas (FASTQ)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Consensus (FASTQ)...</source>
        <translation>📄 Exportar consenso (FASTQ)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The consensus without gaps, with the quality of each base (quality-weighted consensus)</source>
        <translation>El consenso sin huecos, con la calidad de cada base (consenso ponderado por calidad)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📈 Export Edited Trace (SCF)...</source>
        <translation>📈 Exportar cromatograma editado (SCF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected read (or all reads into a folder) as SCF v3 with the edits and trimming</source>
        <translation>La lectura seleccionada (o todas las lecturas en una carpeta) como SCF v3 con las ediciones y el recorte</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Exportar la selección como PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected columns (or the whole alignment) as a vector PDF</source>
        <translation>Las columnas seleccionadas (o todo el alineamiento) como PDF vectorial</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Exportar la selección como PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 Informe PDF / imprimir...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>❌ Exit</source>
        <translation>❌ Salir</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↩ Undo</source>
        <translation>↩ Deshacer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>↪ Redo</source>
        <translation>↪ Rehacer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📋 Copy Sequence</source>
        <translation>📋 Copiar secuencia</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>▭ Select Whole Sequence</source>
        <translation>▭ Seleccionar toda la secuencia</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select the whole read, consensus or reference with the selection (without a selection, the consensus)</source>
        <translation>Seleccionar entera la lectura, el consenso o la referencia con la selección (sin selección, el consenso)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Copiar la selección como imagen</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Find Sequence...</source>
        <translation>🔍 Buscar secuencia...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>◀ Find</source>
        <translation>◀ Buscar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find previous occurrence</source>
        <translation>Buscar la aparición anterior</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match IUPAC codes</source>
        <translation>Considerar los códigos IUPAC</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Codes such as R, Y or N in the query match the bases they stand for</source>
        <translation>Los códigos como R, Y o N de la búsqueda coinciden con las bases que representan</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein (translated)</source>
        <translation>Proteína (traducida)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)</source>
        <translation>Buscar una secuencia de aminoácidos en los seis marcos de la referencia y del consenso (X — cualquier aminoácido)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mismatches: %1</source>
        <translation>Desapareamientos: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>⤵ Go to...</source>
        <translation>⤵ Ir a...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)</source>
        <translation>Ir a una posición de la referencia (o del consenso), una columna (c1234) o una anotación (Ctrl+G)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔖 Bookmark</source>
        <translation>🔖 Marcador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)</source>
        <translation>Poner o quitar un marcador en la selección o en la columna bajo el cursor (Ctrl+B)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📝 Edit Bookmark Note...</source>
        <translation>📝 Editar nota del marcador...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next Bookmark</source>
        <translation>Marcador siguiente</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Previous Bookmark</source>
        <translation>Marcador anterior</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔖 Bookmarks Tab</source>
        <translation>🔖 Pestaña Marcadores</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find ▶</source>
        <translation>Buscar ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next occurrence</source>
        <translation>Buscar la aparición siguiente</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SNP ▶</source>
        <translation>SNP ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to next Single Nucleotide Polymorphism</source>
        <translation>Saltar al siguiente polimorfismo de un solo nucleótido</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>◀ SNP</source>
        <translation>◀ SNP</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to previous Single Nucleotide Polymorphism</source>
        <translation>Saltar al polimorfismo de un solo nucleótido anterior</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔵 Point Heteroplasmy (Double Peaks)</source>
        <translation>🔵 Heteroplasmia puntual (picos dobles)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🔵 Heteroplasmy</source>
        <translation>🔵 Heteroplasmia</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan (PHFinder method); the arrow opens settings and the report</source>
        <translation>Buscar picos dobles (heteroplasmia puntual) en los cromatogramas y marcarlos en cian (método PHFinder); la flecha abre los ajustes y el informe</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Heteroplasmy: double peaks in %n column(s)</source>
        <translation>
            <numerusform>Heteroplasmia: picos dobles en %n columna</numerusform>
            <numerusform>Heteroplasmia: picos dobles en %n columnas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Heteroplasmy Settings...</source>
        <translation>⚙ Ajustes de heteroplasmia...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Detection thresholds (MR, SR, AQ) and the reference region to analyse</source>
        <translation>Umbrales de detección (MR, SR, AQ) y región de la referencia que se analiza</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Heteroplasmy Report...</source>
        <translation>📋 Informe de heteroplasmia...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Table of double peaks per read, with TSV export</source>
        <translation>Tabla de picos dobles por lectura, con exportación a TSV</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PH ▶</source>
        <translation>PH ▶</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>◀ PH</source>
        <translation>◀ PH</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Low Quality</source>
        <translation>✂ Recortar por calidad</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>⚙ Trim Settings...</source>
        <translation>⚙ Ajustes de recorte...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How «Trim Low Quality» trims read ends; trimming of reads when loading</source>
        <translation>Cómo «Recortar por calidad» recorta los extremos de las lecturas; recorte de lecturas al cargarlas</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Vector Primers</source>
        <translation>✂ Recortar cebadores</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends</source>
        <translation>Recortar de los extremos de las lecturas los cebadores mostrados en la biblioteca (M13, T7, SP6, pGEX…)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍+ Bases</source>
        <translation>🔍+ Ancho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase nucleotide base width spacing</source>
        <translation>Aumentar el ancho de las bases</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍- Bases</source>
        <translation>🔍- Ancho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease nucleotide base width spacing</source>
        <translation>Reducir el ancho de las bases</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📈+ Peaks</source>
        <translation>📈+ Picos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase chromatogram peak height amplitude</source>
        <translation>Aumentar la altura de los picos del cromatograma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📉- Peaks</source>
        <translation>📉- Picos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease chromatogram peak height amplitude</source>
        <translation>Reducir la altura de los picos del cromatograma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕+ Row Height</source>
        <translation>↕+ Filas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase the vertical row height of each track</source>
        <translation>Aumentar la altura de la fila de cada pista</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕- Row Height</source>
        <translation>↕- Filas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease the vertical row height of each track</source>
        <translation>Reducir la altura de la fila de cada pista</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔄 Reset Zoom</source>
        <translation>🔄 Restablecer zoom</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset peak height, row height, and horizontal spacing to defaults</source>
        <translation>Restablecer la altura de los picos, la altura de las filas y el ancho de las bases</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔤 Bases Only</source>
        <translation>🔤 Solo bases</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide the chromatograms and show only the base letters; press again to show them</source>
        <translation>Ocultar los cromatogramas y mostrar solo las letras de las bases; pulse de nuevo para mostrarlos</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>🏷 Features</source>
        <translation>🏷 Anotaciones</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+1531"/>
        <source>📋 Differences</source>
        <translation>📋 Diferencias</translation>
    </message>
    <message>
        <location line="-1529"/>
        <source>📋 Export Differences TSV...</source>
        <translation>📋 Exportar diferencias (TSV)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+318"/>
        <location line="+1209"/>
        <source>🎯 Primers</source>
        <translation>🎯 Cebadores</translation>
    </message>
    <message>
        <location line="-1524"/>
        <source>Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)</source>
        <translation>Mostrar u ocultar los sitios de unión de los cebadores de la biblioteca (en la referencia o, si no la hay, en el consenso)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎯 Primers Tab</source>
        <translation>🎯 Pestaña Cebadores</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📥 Import Primers FASTA...</source>
        <translation>📥 Importar cebadores (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Condiciones de Tm...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Salt and primer concentrations for the nearest-neighbor Tm</source>
        <translation>Concentraciones de sal y de cebador para la Tm por vecinos más cercanos</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Diseñar cebadores...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design PCR or sequencing primers for the selection, or check library primers, with Primer3 (a separate program: Alignment → External Tools)</source>
        <translation>Diseñar cebadores de PCR o de secuenciación para la selección, o comprobar los cebadores de la biblioteca, con Primer3 (un programa aparte: Alineamiento → Programas externos)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Sequencing Primers for Weak Regions...</source>
        <translation>🛠 Cebadores para regiones débiles...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design sequencing primers (Primer3) to cover the consensus regions read by fewer than 2 reads or with a mean quality below Q20</source>
        <translation>Diseñar cebadores de secuenciación (Primer3) que cubran las regiones del consenso leídas por menos de 2 lecturas o con una calidad media inferior a Q20</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧮 Calculators</source>
        <translation>🧮 Calculadoras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600 (the selected sequence is filled in)</source>
        <translation>Calculadoras de laboratorio: cantidad y copias de ácido nucleico, ligación, ensamblaje, absorbancia, dilución y molaridad, OD600 (se rellena la secuencia seleccionada)</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+283"/>
        <location line="+1225"/>
        <source>➡ ORFs</source>
        <translation>➡ ORF</translation>
    </message>
    <message>
        <location line="-1506"/>
        <source>Show or hide the ORF arrows of the reference and the consensus (the letter rows ORF A and ORF B stay)</source>
        <translation>Mostrar u ocultar las flechas de ORF de la referencia y del consenso (las filas de letras ORF A y ORF B se quedan)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>➡ ORF Arrows (Ref)</source>
        <translation>➡ Flechas ORF (ref.)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>➡ ORF Arrows (Cons)</source>
        <translation>➡ Flechas ORF (cons.)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+1498"/>
        <source>🌳 Tree</source>
        <translation>🌳 Árbol</translation>
    </message>
    <message>
        <location line="-1497"/>
        <source>Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel</source>
        <translation>Árbol filogenético de las lecturas del cóntigo (Neighbor-Joining o UPGMA) en el panel de análisis</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>➡ ORFs Tab</source>
        <translation>➡ Pestaña ORF</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Min ORF Length...</source>
        <translation>Longitud mínima de ORF...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Minimum ORF Length</source>
        <translation>Longitud mínima de ORF</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shortest ORF to list and draw (amino acids):</source>
        <translation>ORF más corto que se lista y se dibuja (aminoácidos):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF A (Ref)</source>
        <translation>ORF A (ref.)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF B (Cons)</source>
        <translation>ORF B (cons.)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✂ Restriction Sites</source>
        <translation>✂ Sitios de corte</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>⚙ Select Enzymes...</source>
        <translation>⚙ Elegir enzimas...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose which restriction enzymes to show or hide</source>
        <translation>Elegir qué enzimas de restricción se muestran</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>IUPAC Ambiguity</source>
        <translation>Códigos IUPAC</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Quality-weighted</source>
        <translation>Ponderado por calidad</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read bases vote with their Phred quality; close calls become N (like CAP3)</source>
        <translation>Las bases de las lecturas votan con su calidad Phred; los casos ajustados dan N (como CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Majority</source>
        <translation>Mayoría</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Each read base is one vote</source>
        <translation>Cada base de lectura es un voto</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🔄 Auto RC</source>
        <translation>🔄 Auto-RC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically orient complementary reads to match reference strand</source>
        <translation>Orientar automáticamente las lecturas complementarias según la hebra de la referencia</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>✖ Remove Reference (Auto Contig)</source>
        <translation>✖ Quitar referencia (cóntigo automático)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✖ Remove Reference</source>
        <translation>✖ Quitar referencia</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧩 Split into Contigs</source>
        <translation>🧩 Dividir en contigs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧩 Split</source>
        <translation>🧩 Dividir</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧰 External Tools...</source>
        <translation>🧰 Programas externos...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧰 External Tools</source>
        <comment>toolbar: shorter if needed</comment>
        <translation>🧰 Programas externos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bowtie 2, minimap2 and Primer3: status, location and how to install them</source>
        <translation>Bowtie 2, minimap2 y Primer3: estado, ubicación y cómo instalarlos</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>🌐 BLASTn</source>
        <translation>🌐 BLASTn</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send selected region to NCBI BLASTn in web browser</source>
        <translation>Enviar la región seleccionada a NCBI BLASTn en el navegador</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📊 Properties</source>
        <translation>📊 Propiedades</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity</source>
        <translation>Mostrar el perfil de GC, la Tm estimada, el peso molecular y la hidrofobicidad de Kyte-Doolittle</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔊 Read Aloud</source>
        <translation>🔊 Leer en voz alta</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔇 Stop</source>
        <translation>🔇 Parar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project As...</source>
        <translation>💾 Guardar proyecto como...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Gel virtual...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Simulate an agarose gel of the consensus digested with the selected restriction enzymes</source>
        <translation>Simular un gel de agarosa del consenso digerido con las enzimas de restricción elegidas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⌨ Command-line options...</source>
        <translation>⌨ Opciones de línea de comandos...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ℹ About ChromaZ...</source>
        <translation>ℹ Acerca de ChromaZ...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Qt...</source>
        <translation>Acerca de Qt...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;File</source>
        <translation>&amp;Archivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🕘 Open Recent</source>
        <translation>🕘 Recientes</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+220"/>
        <source>📤 Export</source>
        <translation>📤 Exportar</translation>
    </message>
    <message>
        <location line="-201"/>
        <source>&amp;Edit</source>
        <translation>&amp;Editar</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>🔧 Search Options</source>
        <translation>🔧 Opciones de búsqueda</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;View</source>
        <translation>&amp;Ver</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>☰ Header Rows</source>
        <translation>☰ Filas de cabecera</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;Alignment</source>
        <translation>A&amp;lineamiento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧬 Algorithm</source>
        <translation>🧬 Algoritmo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚙ minimap2 Preset</source>
        <translation>⚙ Preajuste de minimap2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚖ Consensus</source>
        <translation>⚖ Consenso</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Analysis</source>
        <translation>A&amp;nálisis</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>&amp;Speech</source>
        <translation>Vo&amp;z</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎙 Select Voice</source>
        <translation>🎙 Elegir voz</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⏱ Speed Presets</source>
        <translation>⏱ Velocidad</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (muy lenta)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (lenta)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (normal)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (más rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (muy rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (doble)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&amp;Help</source>
        <translation>Ay&amp;uda</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>🌐 Language</source>
        <translation>🌐 Idioma</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System default (%1)</source>
        <translation>Predeterminado del sistema (%1)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The new language of the interface is used after ChromaZ is restarted.</source>
        <translation>El nuevo idioma de la interfaz se usará después de reiniciar ChromaZ.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>File &amp; Project</source>
        <translation>Archivo y proyecto</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Export the consensus, the alignment, the reads, traces, images and tables</source>
        <translation>Exportar el consenso, el alineamiento, las lecturas, los cromatogramas, las imágenes y las tablas</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language of the interface (the new language is used after a restart)</source>
        <translation>Idioma de la interfaz (el nuevo idioma se usa tras reiniciar)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment &amp; Assembly</source>
        <translation>Alineamiento y ensamblaje</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Algo: </source>
        <translation> Algoritmo: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select pairwise alignment algorithm</source>
        <translation>Elegir el algoritmo de alineamiento por pares</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Preset: </source>
        <translation> Preajuste: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads</source>
        <translation>Preajuste de minimap2 (-x): map-ont sirve para lecturas Sanger y Nanopore</translation>
    </message>
    <message>
        <location line="+17"/>
        <source> Min Id%: </source>
        <translation> Id% mín.: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum identity threshold to include read into contig</source>
        <translation>Identidad mínima para incluir una lectura en el cóntigo</translation>
    </message>
    <message>
        <location line="+16"/>
        <source> Code: </source>
        <translation> Código: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Genetic Code Translation Table</source>
        <translation>Tabla del código genético para la traducción</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Standard</source>
        <translation>Estándar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vertebrate Mito</source>
        <translation>Mito. de vertebrados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bacterial/Plastid</source>
        <translation>Bacterias/plástidos</translation>
    </message>
    <message>
        <location line="+9"/>
        <source> Refine: </source>
        <translation> Rondas: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)</source>
        <translation>Rondas de refinamiento del consenso: realinear todas las lecturas con el consenso de la ronda anterior (0 = desactivado)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source> Threads: </source>
        <translation> Hilos: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Worker threads for read alignment (auto = number of CPU cores)</source>
        <translation>Hilos para alinear las lecturas (auto = número de núcleos de la CPU)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>View &amp; Zoom</source>
        <translation>Vista y zoom</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Edit &amp; Navigation</source>
        <translation>Edición y navegación</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+807"/>
        <source>Find bases...</source>
        <translation>Buscar bases...</translation>
    </message>
    <message>
        <location line="-796"/>
        <source>Search options: IUPAC codes, mismatches, protein</source>
        <translation>Opciones de búsqueda: códigos IUPAC, desapareamientos, proteína</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Analysis &amp; Tools</source>
        <translation>Análisis y herramientas</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Results &amp; Annotations</source>
        <translation>Resultados y anotaciones</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Text-to-Speech Controls</source>
        <translation>Lectura en voz alta</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Load Reference Sequence</source>
        <translation>Cargar secuencia de referencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Text (*.txt);;All Files (*)</source>
        <translation>Archivos de secuencia (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Texto (*.txt);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+5"/>
        <source>Load Reference</source>
        <translation>Cargar referencia</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not extract a valid sequence from the selected file.</source>
        <translation>No se pudo extraer una secuencia válida del archivo seleccionado.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not read the reference file:
</source>
        <translation>No se pudo leer el archivo de referencia:
</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The reference is %1 bp long; ChromaZ supports references up to %2 bp.</source>
        <translation>La referencia tiene %1 bp; ChromaZ admite referencias de hasta %2 bp.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Reference loaded: %1 (%2 bp%3%4%5)</source>
        <translation>Referencia cargada: %1 (%2 bp%3%4%5)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, circular</source>
        <translation>, circular</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, %1 features</source>
        <translation>, %1 anotaciones</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>, %n primer(s) added to the library</source>
        <translation>
            <numerusform>, %n cebador añadido a la biblioteca</numerusform>
            <numerusform>, %n cebadores añadidos a la biblioteca</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear Workspace</source>
        <translation>Vaciar el área de trabajo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Are you sure you want to remove all loaded tracks and reset the alignment view?</source>
        <translation>¿Seguro que quiere quitar todas las pistas cargadas y restablecer la vista del alineamiento?</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>About ChromaZ</source>
        <translation>Acerca de ChromaZ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger Chromatogram Alignment &amp; Contig Editor&lt;/b&gt;&lt;/p&gt;&lt;p&gt;High-performance cross-platform application for Sanger trace inspection, contig assembly, restriction mapping, and sequence analysis.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Author:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Released under the MIT License.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Built with &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, see Help → About Qt).&lt;/p&gt;&lt;p&gt;Restriction enzyme data: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, a free and independent resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs that ChromaZ only runs; they are not part of ChromaZ.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Alineamiento de cromatogramas Sanger y editor de cóntigos&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Aplicación multiplataforma de alto rendimiento para revisar cromatogramas Sanger, ensamblar cóntigos, hacer mapas de restricción y analizar secuencias.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Autor:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Publicado con la licencia MIT.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Creado con &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, véase Ayuda → Acerca de Qt).&lt;/p&gt;&lt;p&gt;Datos de enzimas de restricción: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, un recurso libre e independiente; los datos de REBASE no tienen coste (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Heteroplasmia puntual: el método de PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) y Primer3 (GPL-2.0-or-later) son programas independientes que ChromaZ solo ejecuta; no forman parte de ChromaZ.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Third-Party Licenses...</source>
        <translation>Licencias de terceros...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The third-party notices could not be read.</source>
        <translation>No se pudieron leer los avisos de terceros.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Third-Party Licenses</source>
        <translation>Licencias de terceros</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open Sequencing / Alignment Files</source>
        <translation>Abrir archivos de secuenciación / alineamiento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)</source>
        <translation>Todos los archivos admitidos (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Texto (*.txt);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>%1 (unsupported format)</source>
        <translation>%1 (formato no admitido)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Files</source>
        <translation>Abrir archivos</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not load:
%1</source>
        <translation>No se pudo cargar:
%1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Project</source>
        <translation>Abrir proyecto</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:
%1</source>
        <translation>No se pudo cargar el proyecto. El archivo puede ser ilegible, estar dañado o no ser un proyecto de ChromaZ:
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open ChromaZ Project</source>
        <translation>Abrir proyecto de ChromaZ</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+24"/>
        <source>ChromaZ Project (*.ChromaZ)</source>
        <translation>Proyecto de ChromaZ (*.ChromaZ)</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Save Project</source>
        <translation>Guardar proyecto</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be saved to:
%1

%2</source>
        <translation>No se pudo guardar el proyecto en:
%1

%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save ChromaZ Project</source>
        <translation>Guardar proyecto de ChromaZ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsaved changes</source>
        <translation>Cambios sin guardar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The workspace has unsaved changes. Save the project before continuing?</source>
        <translation>El área de trabajo tiene cambios sin guardar. ¿Guardar el proyecto antes de continuar?</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Clear list</source>
        <translation>Vaciar la lista</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Recent</source>
        <translation>Recientes</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file no longer exists:
%1</source>
        <translation>El archivo ya no existe:
%1</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+40"/>
        <location line="+3"/>
        <source>Restore session</source>
        <translation>Restaurar sesión</translation>
    </message>
    <message>
        <location line="-41"/>
        <source>An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).
Restore it?</source>
        <translation>Se encontró una sesión guardada automáticamente del %1 (puede que ChromaZ se cerrara de forma inesperada).
¿Restaurarla?</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).
Restore them?</source>
        <translation>
            <numerusform>Se encontró una sesión guardada automáticamente de %n ventana del %1 (es posible que ChromaZ se cerrara inesperadamente).
¿Restaurarla?</numerusform>
            <numerusform>Se encontraron sesiones guardadas automáticamente de %n ventanas del %1 (es posible que ChromaZ se cerrara inesperadamente).
¿Restaurarlas?</numerusform>
        </translation>
    </message>
    <message>
        <location line="+38"/>
        <source>The autosaved session could not be loaded. The file was kept as:
%1</source>
        <translation>No se pudo cargar la sesión guardada automáticamente. El archivo se conservó como:
%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The autosaved session could not be loaded. The file was left in place:
%1</source>
        <translation>No se pudo cargar la sesión guardada automáticamente. El archivo se dejó en su sitio:
%1</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>Move the %n read(s) below the red line into new windows: they are assembled into contigs (Min Id%), one window per contig; reads that join no contig go to one more window</source>
        <translation>
            <numerusform>Mover la %n lectura bajo la línea roja a ventanas nuevas: las lecturas se ensamblan en contigs (Min Id%), una ventana por contig; las que no entran en ningún contig van a otra ventana</numerusform>
            <numerusform>Mover las %n lecturas bajo la línea roja a ventanas nuevas: se ensamblan en contigs (Min Id%), una ventana por contig; las que no entran en ningún contig van a otra ventana</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+35"/>
        <source>All reads are in the contig: nothing to split</source>
        <translation>Todas las lecturas están en el contig: no hay nada que dividir</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Wait until the alignment is finished</source>
        <translation>Espere a que termine el alineamiento</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Assembling contigs from the reads below the line…</source>
        <translation>Ensamblando contigs con las lecturas bajo la línea…</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+26"/>
        <source>Split into Contigs</source>
        <translation>Dividir en contigs</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Splitting cancelled</source>
        <translation>División cancelada</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The reads below the line form no contig at Min Id% = %1%</source>
        <translation>Las lecturas bajo la línea no forman ningún contig con Min Id% = %1%</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Contig %1</source>
        <translation>Contig %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unassembled reads</source>
        <translation>Lecturas sin ensamblar</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n read(s) form no contig: moved to a new window</source>
        <translation>
            <numerusform>%n lectura no forma ningún contig: movida a una ventana nueva</numerusform>
            <numerusform>%n lecturas no forman ningún contig: movidas a una ventana nueva</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n new contig window(s)</source>
        <translation>
            <numerusform>%n ventana de contig nueva</numerusform>
            <numerusform>%n ventanas de contig nuevas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n read(s) joined no contig</source>
        <translation>
            <numerusform>; %n lectura no entró en ningún contig</numerusform>
            <numerusform>; %n lecturas no entraron en ningún contig</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Show or hide the annotations (features) of the reference</source>
        <translation>Mostrar u ocultar las anotaciones de la referencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features</source>
        <translation>La referencia no tiene anotaciones: cargue una referencia GenBank (.gb, .gbk) para ver sus anotaciones</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Differences of the consensus from the reference (the arrow exports them as TSV)</source>
        <translation>Diferencias del consenso respecto a la referencia (la flecha las exporta como TSV)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to see differences</source>
        <translation>Cargue una secuencia de referencia para ver las diferencias</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+264"/>
        <source>No alignment</source>
        <translation>Sin alineamiento</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q&lt;20): %7</source>
        <translation>Columnas: %1   |   Cubiertas: %2 (%3%)   |   Prof. media: %4   |   Prof. máx.: %5   |   Prof. ≥ 2: %6%   |   Columnas Q&lt;20: %7</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>   |   GC: %1%</source>
        <translation>   |   GC: %1%</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+15"/>
        <source>Sequencing Primers for Weak Regions</source>
        <translation>Cebadores para regiones débiles</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>There is no consensus yet: open and align reads first.</source>
        <translation>Todavía no hay consenso: abra y alinee lecturas primero.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Every consensus base is read by at least 2 reads with a mean quality of Q20 or more.</source>
        <translation>Cada base del consenso se lee en al menos 2 lecturas con una calidad media de Q20 o más.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>%n weak region(s) (%1 bp): press «Design» for sequencing primers</source>
        <translation>
            <numerusform>%n región débil (%1 bp): pulse «Diseñar» para obtener cebadores de secuenciación</numerusform>
            <numerusform>%n regiones débiles (%1 bp): pulse «Diseñar» para obtener cebadores de secuenciación</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tm Conditions</source>
        <translation>Condiciones de Tm</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties».</source>
        <translation>Tm por vecinos más cercanos (SantaLucia 1998) de los cebadores de la biblioteca y de la selección en «Propiedades».</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Na⁺ / K⁺:</source>
        <translation>Na⁺ / K⁺:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺:</source>
        <translation>Mg²⁺:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer:</source>
        <translation>Cebador:</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Find protein...</source>
        <translation>Buscar proteína...</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+16"/>
        <source>Go to</source>
        <translation>Ir a</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>position in the reference, c1234 or a feature name</source>
        <translation>posición en la referencia, c1234 o nombre de una anotación</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>position in the consensus or c1234 (column)</source>
        <translation>posición en el consenso o c1234 (columna)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Go to:</source>
        <translation>Ir a:</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+1"/>
        <location line="+4"/>
        <location line="+1"/>
        <source>Export Aligned Reads</source>
        <translation>Exportar lecturas alineadas</translation>
    </message>
    <message>
        <location line="-6"/>
        <location line="+11"/>
        <location line="+23"/>
        <source>There are no reads to export.</source>
        <translation>No hay lecturas que exportar.</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Include the %1 reads excluded from the contig?</source>
        <translation>¿Incluir las %1 lecturas excluidas del cóntigo?</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>The file could not be written:
</source>
        <translation>No se pudo escribir el archivo:
</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Aligned reads written: </source>
        <translation>Lecturas alineadas escritas: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <location line="+3"/>
        <location line="+5"/>
        <source>Export Reads</source>
        <translation>Exportar lecturas</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>As aligned (reverse reads reverse-complemented)</source>
        <translation>Como están alineadas (las lecturas inversas, como complemento inverso)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Original (as read)</source>
        <translation>Originales (como se leyeron)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orientation of the reads:</source>
        <translation>Orientación de las lecturas:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reads written: </source>
        <translation>Lecturas escritas: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <source>Export Consensus FASTQ</source>
        <translation>Exportar consenso FASTQ</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+6"/>
        <source>Export Edited Trace</source>
        <translation>Exportar cromatograma editado</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Export Edited Trace (SCF)</source>
        <translation>Exportar cromatograma editado (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The read has no trace data, or the file could not be written:
</source>
        <translation>La lectura no tiene datos de cromatograma o no se pudo escribir el archivo:
</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Folder for the edited traces of all reads (SCF)</source>
        <translation>Carpeta para los cromatogramas editados de todas las lecturas (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 of %2 reads written as SCF to %3</source>
        <translation>%1 de %2 lecturas escritas como SCF en %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, límite de error %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>bases below Phred %1</source>
        <translation>bases por debajo de Phred %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>; reads that would become shorter than %1 bases stay whole</source>
        <translation>; las lecturas que quedarían más cortas que %1 bases se mantienen enteras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the low-quality ends of all reads now (%1).
The arrow opens Trim Settings.</source>
        <translation>Recortar ahora los extremos de baja calidad de todas las lecturas (%1).
La flecha abre los ajustes de recorte.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>⚖ Consensus: Majority</source>
        <translation>⚖ Por mayoría</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>⚖ Consensus: Quality</source>
        <translation>⚖ Por calidad</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: each read base is one vote (click to change)</source>
        <translation>Consenso: cada base de lectura es un voto (pulse para cambiar)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: read bases vote with their Phred quality (click to change)</source>
        <translation>Consenso: las bases de las lecturas votan con su calidad Phred (pulse para cambiar)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Analysis Panel</source>
        <translation>Panel de análisis</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🗺 Coverage</source>
        <translation>🗺 Cobertura</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🛠 Design...</source>
        <translation>🛠 Diseñar...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check with Primer3</source>
        <translation>🔍 Comprobar con Primer3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tm, GC, self-dimers, hairpin and 3&apos; end stability by Primer3 for the primers selected in this table (all primers when no row is selected); they are ticked in the «Design Primers» window</source>
        <translation>Tm, GC, autodímeros, horquilla y estabilidad del extremo 3&apos; calculados por Primer3 para los cebadores seleccionados en esta tabla (todos si no hay ninguna fila seleccionada); en la ventana «Diseñar cebadores» quedan marcados</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>🔖 Bookmarks</source>
        <translation>🔖 Marcadores</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>🗂 Analysis Panel</source>
        <translation>🗂 Panel de análisis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show or hide the analysis panel at the bottom of the window</source>
        <translation>Mostrar u ocultar el panel de análisis en la parte inferior de la ventana</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Command-line options</source>
        <translation>Opciones de línea de comandos</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Find Sequence</source>
        <translation>Buscar secuencia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nucleotide query string:</source>
        <translation>Secuencia de nucleótidos que buscar:</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>minimap2 -x %1</source>
        <translation>minimap2 -x %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needs minimap2 2.%1 or later (installed: %2)</source>
        <translation>Necesita minimap2 2.%1 o posterior (instalado: %2)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Align the reads to the reference with %1 (external program)</source>
        <translation>Alinear las lecturas con la referencia con %1 (programa externo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to enable %1</source>
        <translation>Cargue una secuencia de referencia para activar %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Forget the loaded reference: build the contig from the reads again and re-align</source>
        <translation>Olvidar la referencia cargada: volver a construir el cóntigo a partir de las lecturas y realinear</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No reference is loaded: the contig is built from the reads</source>
        <translation>No hay referencia cargada: el cóntigo se construye a partir de las lecturas</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>%1 GB</source>
        <translation>%1 GB</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1 MB</source>
        <translation>%1 MB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Large Read Set</source>
        <translation>Conjunto grande de lecturas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; contains %2 reads (%3 bases). Loading all of them needs about %4 of memory and makes the alignment slow.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; contiene %2 lecturas (%3 bases). Cargarlas todas necesita unos %4 de memoria y hace lento el alineamiento.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reads to load:</source>
        <translation>Lecturas que cargar:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Load All</source>
        <translation>Cargar todas</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A random sample (always the same for the same file), in the original order</source>
        <translation>Una muestra aleatoria (siempre la misma para el mismo archivo), en el orden original</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The longest reads, in the original order</source>
        <translation>Las lecturas más largas, en el orden original</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Random %1</source>
        <translation>Aleatorias: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Longest %1</source>
        <translation>Más largas: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Turn on 🔵 Heteroplasmy to find double peaks</source>
        <translation>Active 🔵 Heteroplasmia para buscar picos dobles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks found with the current settings</source>
        <translation>No se encontraron picos dobles con los ajustes actuales</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Jump to the next double peak (point heteroplasmy)</source>
        <translation>Saltar al siguiente pico doble (heteroplasmia puntual)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to the previous double peak (point heteroplasmy)</source>
        <translation>Saltar al pico doble anterior (heteroplasmia puntual)</translation>
    </message>
</context>
<context>
    <name>MiniMapWidget</name>
    <message>
        <location filename="../minimapwidget.cpp" line="+41"/>
        <source>No alignment</source>
        <translation>Sin alineamiento</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>max depth %1</source>
        <translation>prof. máx. %1</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>n/a</source>
        <translation>n/d</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Column %1
Depth: %2
Mean Phred: %3</source>
        <translation>Columna %1
Profundidad: %2
Phred medio: %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
GC (50-bp window): %1 %</source>
        <translation>
GC (ventana de 50 bp): %1 %</translation>
    </message>
</context>
<context>
    <name>Minimap2</name>
    <message>
        <location filename="../minimap2.cpp" line="+84"/>
        <source>lr:hq — accurate long reads (Q20+)</source>
        <translation>lr:hq — lecturas largas precisas (Q20+)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sr — short reads</source>
        <translation>sr — lecturas cortas</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>minimap2 was not found.</source>
        <translation>No se encontró minimap2.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown minimap2 preset: %1</source>
        <translation>Preajuste de minimap2 desconocido: %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not create a temporary folder for minimap2: %1</source>
        <translation>No se pudo crear una carpeta temporal para minimap2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>minimap2: aligning reads</source>
        <translation>minimap2: alineando lecturas</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>minimap2 did not write its result (%1).</source>
        <translation>minimap2 no escribió su resultado (%1).</translation>
    </message>
</context>
<context>
    <name>OrfsTab</name>
    <message>
        <location filename="../orfstab.cpp" line="+37"/>
        <source>%1 ORF %2 %3..%4</source>
        <translation>%1 ORF %2 %3..%4</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ref</source>
        <translation>Ref</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cons</source>
        <translation>Cons</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Min length:</source>
        <translation>Longitud mín.:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortest ORF to list and to draw (amino acids, without the stop codon)</source>
        <translation>ORF más corto que se lista y se dibuja (aminoácidos, sin el codón de parada)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Starts:</source>
        <translation> Inicios:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ATG + alternative</source>
        <translation>ATG + alternativos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop to stop</source>
        <translation>De parada a parada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start codons: ATG; ATG and the alternative starts of the genetic code (toolbar «Code»); or any codon after a stop</source>
        <translation>Codones de inicio: ATG; ATG y los inicios alternativos del código genético (barra «Código»); o cualquier codón tras una parada</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Protein</source>
        <translation>Copiar proteína</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the protein of the selected ORF</source>
        <translation>Copiar la proteína del ORF seleccionado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy DNA</source>
        <translation>Copiar ADN</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the DNA of the selected ORF (5&apos;→3&apos; on its strand)</source>
        <translation>Copiar el ADN del ORF seleccionado (5&apos;→3&apos; en su hebra)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein Properties...</source>
        <translation>Propiedades de la proteína...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass, composition and hydrophobicity of the selected ORF protein</source>
        <translation>Masa, composición e hidrofobicidad de la proteína del ORF seleccionado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export Proteins (FASTA)...</source>
        <translation>Exportar proteínas (FASTA)...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the proteins of all listed ORFs</source>
        <translation>Guardar las proteínas de todos los ORF de la lista</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sequence</source>
        <translation>Secuencia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Frame</source>
        <translation>Marco</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start</source>
        <translation>Inicio</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>End</source>
        <translation>Fin</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Hebra</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (aa)</source>
        <translation>Longitud (aa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Partial</source>
        <translation>Parcial</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass (kDa)</source>
        <translation>Masa (kDa)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No stop codon before the end of the sequence</source>
        <translation>Sin codón de parada antes del final de la secuencia</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Reference</source>
        <translation>Referencia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Contig</source>
        <translation>Cóntigo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>Consenso</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>partial</source>
        <translation>parcial</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>  %n ORF(s) on the reference, %1 on the consensus</source>
        <translation>
            <numerusform>  %n ORF en la referencia, %1 en el consenso</numerusform>
            <numerusform>  %n ORF en la referencia, %1 en el consenso</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>  %n ORF(s) on the consensus</source>
        <translation>
            <numerusform>  %n ORF en el consenso</numerusform>
            <numerusform>  %n ORF en el consenso</numerusform>
        </translation>
    </message>
    <message>
        <location line="+45"/>
        <location line="+2"/>
        <source>Export ORF Proteins</source>
        <translation>Exportar proteínas de ORF</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>No se pudo escribir el archivo:
%1</translation>
    </message>
</context>
<context>
    <name>PhReportDialog</name>
    <message>
        <location filename="../heteroplasmydialogs.cpp" line="+27"/>
        <source>Double peak</source>
        <translation>Pico doble</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks</source>
        <translation>Sin picos dobles</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skipped: mean quality %1 &lt; %2</source>
        <translation>Omitida: calidad media %1 &lt; %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: no chromatogram</source>
        <translation>Omitida: sin cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: the read does not cover the region</source>
        <translation>Omitida: la lectura no cubre la región</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not aligned yet</source>
        <translation>Omitida: aún sin alinear</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not in the contig</source>
        <translation>Omitida: no está en el cóntigo</translation>
    </message>
    <message>
        <location line="+116"/>
        <source>Point Heteroplasmy Report</source>
        <translation>Informe de heteroplasmia puntual</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track</source>
        <translation>Pista</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Hebra</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref pos</source>
        <translation>Pos. ref.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Column</source>
        <translation>Columna</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Read base</source>
        <translation>Pos. en lectura</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Called</source>
        <translation>Leída</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main</source>
        <translation>Principal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary</source>
        <translation>Secundaria</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ratio %</source>
        <translation>Relación %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main height</source>
        <translation>Altura principal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary height</source>
        <translation>Altura secundaria</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Q media</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>Estado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Double-click a double peak to show it in the alignment</source>
        <translation>Haga doble clic en un pico doble para verlo en el alineamiento</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>💾 Export TSV...</source>
        <translation>💾 Exportar TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n double peak(s)</source>
        <translation>
            <numerusform>%n pico doble</numerusform>
            <numerusform>%n picos dobles</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source> in %1 of %n analysed read(s)</source>
        <translation>
            <numerusform> en %1 de %n lectura analizada</numerusform>
            <numerusform> en %1 de %n lecturas analizadas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>. MR %1 %, SR %2, AQ %3</source>
        <translation>. MR %1 %, SR %2, AQ %3</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>, region %1–%2</source>
        <translation>, región %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region from %1</source>
        <translation>, región desde %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region up to %1</source>
        <translation>, región hasta %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Highlighting in the alignment is off (🔵 Heteroplasmy).</source>
        <translation> El resaltado en el alineamiento está desactivado (🔵 Heteroplasmia).</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+6"/>
        <source>Export Heteroplasmy Report</source>
        <translation>Exportar informe de heteroplasmia</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Tab-separated values (*.tsv);;All files (*)</source>
        <translation>Valores separados por tabulaciones (*.tsv);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not write %1: %2</source>
        <translation>No se pudo escribir %1: %2</translation>
    </message>
</context>
<context>
    <name>PhSettingsDialog</name>
    <message>
        <location line="-185"/>
        <source>Point Heteroplasmy Settings</source>
        <translation>Ajustes de heteroplasmia puntual</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find and highlight double peaks (point heteroplasmy)</source>
        <translation>Buscar y resaltar picos dobles (heteroplasmia puntual)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>MR: a base is reported when its secondary peak is at least this percentage of the main peak.</source>
        <translation>MR: se informa de una base cuando su pico secundario es al menos este porcentaje del pico principal.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Main ratio (MR):</source>
        <translation>Relación principal (MR):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off.</source>
        <translation>SR: los picos secundarios de las tres bases vecinas de cada lado no deben superar SR × el pico secundario, para que un pico doble real destaque sobre el ruido de fondo. 100 desactiva este filtro.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Secondary ratio (SR):</source>
        <translation>Relación secundaria (SR):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AQ: reads whose mean Phred quality in the analysed region is lower are skipped (reads without quality values are always analysed). 0 turns this filter off.</source>
        <translation>AQ: se omiten las lecturas cuya calidad Phred media en la región analizada sea menor (las lecturas sin valores de calidad se analizan siempre). 0 desactiva este filtro.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum mean quality (AQ):</source>
        <translation>Calidad media mínima (AQ):</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>start of each read</source>
        <translation>inicio de cada lectura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>First reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Primera posición de la referencia que se analiza (desde 1, sin contar huecos); 0 — sin límite.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region from:</source>
        <translation>Región desde:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>end of each read</source>
        <translation>final de cada lectura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Last reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Última posición de la referencia que se analiza (desde 1, sin contar huecos); 0 — sin límite.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region to:</source>
        <translation>Región hasta:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.</source>
        <translation>Método: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Valores predeterminados MR 20 %, SR 0.4, AQ 40. La región solo se mantiene en esta sesión.</translation>
    </message>
</context>
<context>
    <name>Primer3</name>
    <message>
        <location filename="../primer3.cpp" line="+302"/>
        <source>Primer3 (primer3_core and its primer3_config folder) was not found.</source>
        <translation>No se encontró Primer3 (primer3_core y su carpeta primer3_config).</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Primer3 could not be started (%1): %2</source>
        <translation>No se pudo iniciar Primer3 (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Primer3 did not finish within %1 s.</source>
        <translation>Primer3 no terminó en %1 s.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Primer3 stopped unexpectedly</source>
        <translation>Primer3 se detuvo de forma inesperada</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 failed (exit code %1)</source>
        <translation>Primer3 falló (código de salida %1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 returned %1 of %2 results</source>
        <translation>Primer3 devolvió %1 de %2 resultados</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>the primer has no sequence</source>
        <translation>el cebador no tiene secuencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 checks primers of up to %1 nt</source>
        <translation>Primer3 comprueba cebadores de hasta %1 nt</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)</source>
        <translation>Primer3 solo comprueba cebadores de A, C, G, T y N (sin otros códigos IUPAC)</translation>
    </message>
</context>
<context>
    <name>PrimerDesignDialog</name>
    <message>
        <location filename="../primerdesigndialog.cpp" line="+51"/>
        <source>Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ&apos;s Tm of the same primer.</source>
        <translation>Calculado por Primer3 (SantaLucia 1998, como ChromaZ) con las concentraciones de sal y de cebador de «Condiciones de Tm»; Primer3 también cuenta 0.6 mM de dNTP, que fijan Mg²⁺, por lo que su Tm suele ser 1–2 °C menor que la Tm del mismo cebador en ChromaZ.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; well below the annealing temperature is safe.</source>
        <translation>Temperatura de fusión de la estructura predicha (valores *_TH de Primer3): cuanto más baja, mejor; muy por debajo de la temperatura de hibridación es seguro.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Design Primers (Primer3)</source>
        <translation>Diseñar cebadores (Primer3)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The consensus (bases below Q20 are avoided) or the loaded reference, without gaps</source>
        <translation>El consenso (se evitan las bases por debajo de Q20) o la referencia cargada, sin huecos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Template:</source>
        <translation>Molde:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PCR primers around the target</source>
        <translation>Cebadores de PCR alrededor de la diana</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequencing primers to cover the target</source>
        <translation>Cebadores de secuenciación que cubren la diana</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check library primers</source>
        <translation>Comprobar cebadores de la biblioteca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Task:</source>
        <translation>Tarea:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>e.g. 120-480; several for sequencing: 1-120, 860-1230</source>
        <translation>p. ej., 120-480; varias para secuenciación: 1-120, 860-1230</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Positions in the template without gaps, from 1</source>
        <translation>Posiciones en el molde sin huecos, desde 1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Selection</source>
        <translation>Usar selección</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take the target from the selection in the alignment</source>
        <translation>Tomar la diana de la selección en el alineamiento</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Target:</source>
        <translation>Diana:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>auto: the target length + 40</source>
        <translation>auto: longitud de la diana + 40</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>auto: the target length + 400</source>
        <translation>auto: longitud de la diana + 400</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>to</source>
        <translation>a</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Product size:</source>
        <translation>Tamaño del producto:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pairs to return:</source>
        <translation>Pares que devolver:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases after a primer are not counted</source>
        <translation>Distancia entre cebadores de la misma hebra (PRIMER_SEQUENCING_SPACING); las primeras 50 bases tras un cebador no cuentan</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Usable read length:</source>
        <translation>Longitud útil de lectura:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tick All</source>
        <translation>Marcar todos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Untick All</source>
        <translation>Desmarcar todos</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+19"/>
        <source>min</source>
        <translation>mín.</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+19"/>
        <source>opt</source>
        <translation>ópt.</translation>
    </message>
    <message>
        <location line="-18"/>
        <location line="+19"/>
        <source>max</source>
        <translation>máx.</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Primer length (nt):</source>
        <translation>Longitud del cebador (nt):</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Primer Tm:</source>
        <translation>Tm del cebador:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Condiciones de Tm...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Select rows to see the primers as dashed arrows in the «Primer sites» row</source>
        <translation>Seleccione filas para ver los cebadores como flechas discontinuas en la fila de sitios de cebadores</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Add to Library</source>
        <translation>🎯 Añadir a la biblioteca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the selected primers (all, when no row is selected) to the primer library as «&lt;name&gt;_F1», «&lt;name&gt;_R1», …</source>
        <translation>Añadir los cebadores seleccionados (todos, si no hay ninguna fila seleccionada) a la biblioteca de cebadores como «&lt;nombre&gt;_F1», «&lt;nombre&gt;_R1», …</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Table</source>
        <translation>📋 Copiar tabla</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Select a region in the alignment first.</source>
        <translation>Seleccione primero una región en el alineamiento.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancelling…</source>
        <translation>Cancelando…</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Consensus (%1 bp)</source>
        <translation>Consenso (%1 bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reference (%1 bp)</source>
        <translation>Referencia (%1 bp)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>🔍 Check</source>
        <translation>🔍 Comprobar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🛠 Design</source>
        <translation>🛠 Diseñar</translation>
    </message>
    <message numerus="yes">
        <location line="+394"/>
        <source>%n of %1 primer(s) ticked: press «Check Ticked».</source>
        <translation>
            <numerusform>%n de %1 cebador marcado: pulse «Comprobar marcados».</numerusform>
            <numerusform>%n de %1 cebadores marcados: pulse «Comprobar marcados».</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Sitios: en la referencia, + cadena directa y − inversa, posiciones desde 1 (hasta 2 desapareamientos, las últimas 8 bases exactas).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Sitios: en el consenso, + cadena directa y − inversa, posiciones desde 1 (hasta 2 desapareamientos, las últimas 8 bases exactas).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No template: binding sites are not searched.</source>
        <translation>Sin molde: no se buscan sitios de unión.</translation>
    </message>
    <message>
        <location line="-330"/>
        <source>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures are calculated by Primer3.</source>
        <translation>Na⁺ %1 mM, Mg²⁺ %2 mM, cebador %3 nM — de «Condiciones de Tm»; Primer3 calcula la Tm y las estructuras secundarias.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Cannot read the target «%1»: use ranges like 120-480.</source>
        <translation>No se puede leer la diana «%1»: use intervalos como 120-480.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The target %1-%2 is outside the template (1-%3).</source>
        <translation>La diana %1-%2 está fuera del molde (1-%3).</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>There is no template: align reads or load a reference first.</source>
        <translation>No hay molde: alinee lecturas o cargue una referencia primero.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter a target (for example 120-480) or use the selection.</source>
        <translation>Introduzca una diana (por ejemplo, 120-480) o use la selección.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>PCR primers are designed around one target: enter a single range.</source>
        <translation>Los cebadores de PCR se diseñan alrededor de una sola diana: introduzca un único intervalo.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Design Primers</source>
        <translation>Diseñar cebadores</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Primer3 was not found.</source>
        <translation>No se encontró Primer3.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in Alignment → External Tools, or choose its folder there.</source>
        <translation>Primer3 (GPL-2.0-or-later) es un programa aparte que ChromaZ ejecuta pero no incluye. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: descárguelo en Alineamiento → Programas externos o elija allí su carpeta.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>External Tools...</source>
        <translation>Programas externos...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Running Primer3…</source>
        <translation>Ejecutando Primer3…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>The template has changed: run the design again.</source>
        <translation>El molde ha cambiado: vuelva a ejecutar el diseño.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Left primer (5&apos;→3&apos;)</source>
        <translation>Cebador izquierdo (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Right primer (5&apos;→3&apos;)</source>
        <translation>Cebador derecho (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm L / R (°C)</source>
        <translation>Tm I / D (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC L / R (%)</source>
        <translation>GC I / D (%)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Product (bp)</source>
        <translation>Producto (bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dimers L / R / pair (°C)</source>
        <translation>Dímeros I / D / par (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Hairpins L / R (°C)</source>
        <translation>Horquillas I / D (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+30"/>
        <source>Penalty</source>
        <translation>Penalización</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C
Self-dimers L any %5 / 3&apos; %6, R any %7 / 3&apos; %8; pair any %9 / 3&apos; %10 °C
3&apos; end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14</source>
        <translation>Izquierdo %1 (+), derecho %2 (−); producto %3 bp, Tm del producto %4 °C
Autodímeros I cualquiera %5 / 3&apos; %6, D cualquiera %7 / 3&apos; %8; par cualquiera %9 / 3&apos; %10 °C
ΔG del extremo 3&apos; I %11, D %12 kcal/mol; penalizaciones I %13, D %14</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Primer3 found no primer pairs.</source>
        <translation>Primer3 no encontró pares de cebadores.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n primer pair(s) (best first).</source>
        <translation>
            <numerusform>%n par de cebadores (el mejor primero).</numerusform>
            <numerusform>%n pares de cebadores (los mejores primero).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Primer (5&apos;→3&apos;)</source>
        <translation>Cebador (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Hebra</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position</source>
        <translation>Posición</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+31"/>
        <source>Tm (°C)</source>
        <translation>Tm (°C)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>GC (%)</source>
        <translation>GC (%)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+32"/>
        <source>Dimers any / 3&apos; (°C)</source>
        <translation>Dímeros cualquiera / 3&apos; (°C)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>Hairpin (°C)</source>
        <translation>Horquilla (°C)</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Reads %1 from %2; 3&apos; end ΔG %3 kcal/mol</source>
        <translation>Lee %1 desde %2; ΔG del extremo 3&apos; %3 kcal/mol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>leftwards (reverse strand)</source>
        <translation>hacia la izquierda (hebra inversa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>rightwards (forward strand)</source>
        <translation>hacia la derecha (hebra directa)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Primer3 found no sequencing primers.</source>
        <translation>Primer3 no encontró cebadores de secuenciación.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n sequencing primer(s) (forward reads rightwards, reverse leftwards).</source>
        <translation>
            <numerusform>%n cebador de secuenciación (los directos leen hacia la derecha, los inversos hacia la izquierda).</numerusform>
            <numerusform>%n cebadores de secuenciación (los directos leen hacia la derecha, los inversos hacia la izquierda).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer</source>
        <translation>Cebador</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Secuencia (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (strand, position)</source>
        <translation>Sitios (cadena, posición)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>3&apos; end ΔG (kcal/mol)</source>
        <translation>ΔG del extremo 3&apos; (kcal/mol)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Notes</source>
        <translation>Notas</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>not checked (Primer3 stopped earlier)</source>
        <translation>sin comprobar (Primer3 se detuvo antes)</translation>
    </message>
    <message numerus="yes">
        <location line="-236"/>
        <source>Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3&apos; end stability); %n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.</source>
        <translation>
            <numerusform>Marque los cebadores de la biblioteca que se comprobarán con Primer3 (Tm, GC, autodímeros, horquilla, estabilidad del extremo 3&apos;); %n marcado. Los sitios de unión en el molde se muestran al instante; seleccione filas para verlos en el alineamiento.</numerusform>
            <numerusform>Marque los cebadores de la biblioteca que se comprobarán con Primer3 (Tm, GC, autodímeros, horquilla, estabilidad del extremo 3&apos;); %n marcados. Los sitios de unión en el molde se muestran al instante; seleccione filas para verlos en el alineamiento.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check Ticked</source>
        <translation>🔍 Comprobar marcados</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter the target and press «Design» for PCR primer pairs.</source>
        <translation>Indique la diana y pulse «Diseñar» para pares de cebadores de PCR.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter the target(s) and press «Design» for sequencing primers.</source>
        <translation>Indique la(s) diana(s) y pulse «Diseñar» para cebadores de secuenciación.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Tick the primers to check in the first column.</source>
        <translation>Marque en la primera columna los cebadores que desea comprobar.</translation>
    </message>
    <message>
        <location line="+90"/>
        <location line="+158"/>
        <source>Primer3: %1</source>
        <translation>Primer3: %1</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>no result</source>
        <translation>sin resultado</translation>
    </message>
    <message numerus="yes">
        <location line="+126"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (cadena %2), %n desapareamiento</numerusform>
            <numerusform>%1 (cadena %2), %n desapareamientos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>inversa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>directa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No binding site on the template (up to 2 mismatches, the last 8 bases exact)</source>
        <translation>Ningún sitio de unión en el molde (hasta 2 desapareamientos, las últimas 8 bases exactas)</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%n primer(s) checked</source>
        <translation>
            <numerusform>%n cebador comprobado</numerusform>
            <numerusform>%n cebadores comprobados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n not checked (see Notes)</source>
        <translation>
            <numerusform>, %n sin comprobar (véase Notas)</numerusform>
            <numerusform>, %n sin comprobar (véase Notas)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Warning: %1</source>
        <translation>Advertencia: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tick to check this primer with Primer3</source>
        <translation>Marque para comprobar este cebador con Primer3</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>reference</source>
        <translation>referencia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>consensus</source>
        <translation>consenso</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Primer3 %1, %2 %3 (%4), Tm %5 °C</source>
        <translation>Primer3 %1, %2 %3 (%4), Tm %5 °C</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PCR pair %1, product %2 bp</source>
        <translation>Par de PCR %1, producto %2 bp</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>sequencing primer</source>
        <translation>cebador de secuenciación</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n primer(s) added to the library (%1).</source>
        <translation>
            <numerusform>%n cebador añadido a la biblioteca (%1).</numerusform>
            <numerusform>%n cebadores añadidos a la biblioteca (%1).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These primers are already in the library.</source>
        <translation>Estos cebadores ya están en la biblioteca.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n row(s) copied as tab-separated text.</source>
        <translation>
            <numerusform>%n fila copiada como texto separado por tabulaciones.</numerusform>
            <numerusform>%n filas copiadas como texto separado por tabulaciones.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrimersTab</name>
    <message>
        <location filename="../primerstab.cpp" line="+55"/>
        <source>Add...</source>
        <translation>Añadir...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add a primer by name and sequence</source>
        <translation>Añadir un cebador por nombre y secuencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste</source>
        <translation>Pegar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from the clipboard: lines «name&lt;TAB&gt;sequence» or FASTA</source>
        <translation>Añadir cebadores desde el portapapeles: líneas «nombre&lt;TAB&gt;secuencia» o FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Import FASTA...</source>
        <translation>Importar FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from a FASTA file</source>
        <translation>Añadir cebadores desde un archivo FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export FASTA...</source>
        <translation>Exportar FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the selected primers (or all) as FASTA</source>
        <translation>Guardar los cebadores seleccionados (o todos) como FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Remove the selected own primers (built-in primers can only be hidden)</source>
        <translation>Quitar los cebadores propios seleccionados (los integrados solo se pueden ocultar)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Secuencia (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Longitud</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm °C</source>
        <translation>Tm °C</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC %</source>
        <translation>GC %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Ref)</source>
        <translation>Sitios (ref.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Cons)</source>
        <translation>Sitios (cons.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the binding sites in the «Primer sites» row and use the primer for vector trimming (the Primer3 check uses the selected rows instead)</source>
        <translation>Mostrar los sitios de unión en la fila «CEBADORES» y usar el cebador para recortar el vector (la comprobación con Primer3 usa las filas seleccionadas)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Binding sites: + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact); double-click a row to show its first site</source>
        <translation>Sitios de unión: + cadena directa y − inversa, posiciones desde 1 (hasta 2 desapareamientos, las últimas 8 bases exactas); doble clic en una fila para mostrar su primer sitio</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)</source>
        <translation>Tm por vecinos más cercanos con las «Condiciones de Tm» (menú 🎯 Cebadores)</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Built-in primer (Addgene sequencing primers list): can be hidden, not removed</source>
        <translation>Cebador integrado (lista de cebadores de secuenciación de Addgene): se puede ocultar, no quitar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Added for this session (--primers): not saved</source>
        <translation>Añadido para esta sesión (--primers): no se guarda</translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (cadena %2), %n desapareamiento</numerusform>
            <numerusform>%1 (cadena %2), %n desapareamientos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>inversa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>directa</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>built-in</source>
        <translation>integrado</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>built-in: %1</source>
        <translation>integrado: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>this session: %1</source>
        <translation>esta sesión: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n primer(s), %1 shown</source>
        <translation>
            <numerusform>%n cebador, %1 mostrados</numerusform>
            <numerusform>%n cebadores, %1 mostrados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+43"/>
        <location line="+14"/>
        <location line="+10"/>
        <source>Add Primer</source>
        <translation>Añadir cebador</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>5&apos;→3&apos;, IUPAC codes allowed</source>
        <translation>5&apos;→3&apos;, se admiten códigos IUPAC</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Nombre:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence:</source>
        <translation>Secuencia:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Nota:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N).</source>
        <translation>Introduzca un nombre y una secuencia de códigos de nucleótidos IUPAC (A C G T R Y S W K M B D H V N).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This primer is already in the library.</source>
        <translation>Este cebador ya está en la biblioteca.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste Primers</source>
        <translation>Pegar cebadores</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The clipboard has no primers: expected lines «name&lt;TAB&gt;sequence» or FASTA.</source>
        <translation>El portapapeles no tiene cebadores: se esperan líneas «nombre&lt;TAB&gt;secuencia» o FASTA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> · %1 pasted</source>
        <translation> · %1 pegados</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+2"/>
        <source>Import Primers</source>
        <translation>Importar cebadores</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)</source>
        <translation>FASTA (*.fasta *.fa *.fas *.txt);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be read:
</source>
        <translation>No se pudo leer el archivo:
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No primers were found in the file.</source>
        <translation>No se encontraron cebadores en el archivo.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 of %2 primers added (the others are already in the library).</source>
        <translation>%1 de %2 cebadores añadidos (los demás ya están en la biblioteca).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+4"/>
        <source>Export Primers</source>
        <translation>Exportar cebadores</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
</source>
        <translation>No se pudo escribir el archivo:
</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Remove Primers</source>
        <translation>Quitar cebadores</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Built-in primers cannot be removed; untick «Show» to hide them.</source>
        <translation>Los cebadores integrados no se pueden quitar; desmarque «Mostrar» para ocultarlos.</translation>
    </message>
</context>
<context>
    <name>SnapGene</name>
    <message>
        <location filename="../snapgene.cpp" line="+128"/>
        <source>The file could not be opened.</source>
        <translation>No se pudo abrir el archivo.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file is larger than 50 MB.</source>
        <translation>El archivo ocupa más de 50 MB.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The file is damaged (a truncated packet header).</source>
        <translation>El archivo está dañado (cabecera de paquete truncada).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file is damaged (a packet is longer than the rest of the file).</source>
        <translation>El archivo está dañado (un paquete es más largo que el resto del archivo).</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+23"/>
        <source>This is not a SnapGene .dna file.</source>
        <translation>No es un archivo .dna de SnapGene.</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>The DNA packet is empty.</source>
        <translation>El paquete de ADN está vacío.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>The file has no DNA sequence.</source>
        <translation>El archivo no tiene secuencia de ADN.</translation>
    </message>
</context>
<context>
    <name>ToolIO</name>
    <message>
        <location filename="../samalign.cpp" line="+175"/>
        <source>Could not write %1: %2</source>
        <translation>No se pudo escribir %1: %2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 could not be started (%2): %3</source>
        <translation>No se pudo iniciar %1 (%2): %3</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 stopped unexpectedly%2</source>
        <translation>%1 se detuvo de forma inesperada%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 failed (exit code %2)%3</source>
        <translation>%1 falló (código de salida %2)%3</translation>
    </message>
</context>
<context>
    <name>TreeTab</name>
    <message>
        <location filename="../treetab.cpp" line="+168"/>
        <source>Neighbor-Joining</source>
        <translation>Neighbor-Joining</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Neighbor-Joining: unrooted tree, rooted at the reference or at the midpoint; UPGMA: rooted tree that assumes a constant rate</source>
        <translation>Neighbor-Joining: árbol sin raíz, enraizado en la referencia o en el punto medio del camino más largo; UPGMA: árbol enraizado que supone una tasa constante</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Jukes–Cantor</source>
        <translation>Jukes–Cantor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>p-distance</source>
        <translation>distancia p</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Distance: share of differing bases (p-distance) or its Jukes–Cantor correction for multiple substitutions. Only columns where both sequences have A, C, G or T are compared</source>
        <translation>Distancia: proporción de bases distintas (distancia p) o su corrección de Jukes–Cantor para sustituciones múltiples. Solo se comparan las columnas donde ambas secuencias tienen A, C, G o T</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Min overlap:</source>
        <translation> Solapamiento mín.:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> bp</source>
        <translation> pb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree</source>
        <translation>Mínimo de columnas comparadas para un par de secuencias; las secuencias que se solapan menos quedan fuera del árbol</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reference</source>
        <translation>Referencia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reference to the tree and root the Neighbor-Joining tree at it</source>
        <translation>Añadir la referencia al árbol y enraizar en ella el árbol Neighbor-Joining</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reads below the line</source>
        <translation>Lecturas bajo la línea</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reads below the red line (not in the contig), in red</source>
        <translation>Añadir en rojo las lecturas bajo la línea roja (fuera del cóntigo)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📤 Export</source>
        <translation>📤 Exportar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Newick</source>
        <translation>Copiar Newick</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Newick...</source>
        <translation>Guardar Newick...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Image (PNG, PDF)...</source>
        <translation>Guardar imagen (PNG, PDF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Distance Matrix</source>
        <translation>Copiar matriz de distancias</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Too many sequences for a tree: %1 (at most %2)</source>
        <translation>Demasiadas secuencias para un árbol: %1 (máximo %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>A tree needs at least 2 sequences that overlap by %n column(s) or more</source>
        <translation>
            <numerusform>Un árbol necesita al menos 2 secuencias que se solapen en %n columna o más</numerusform>
            <numerusform>Un árbol necesita al menos 2 secuencias que se solapen en %n columnas o más</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n sequence(s)</source>
        <translation>
            <numerusform>%n secuencia</numerusform>
            <numerusform>%n secuencias</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rooted at the reference</source>
        <translation>enraizado en la referencia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>midpoint root</source>
        <translation>raíz en el punto medio</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>scale: substitutions per site</source>
        <translation>escala: sustituciones por sitio</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>scale: differences per site</source>
        <translation>escala: diferencias por sitio</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>not in the tree (overlap &lt; %1 bp): %2</source>
        <translation>fuera del árbol (solapamiento &lt; %1 pb): %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Save Tree (Newick)</source>
        <translation>Guardar árbol (Newick)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Newick (*.nwk *.newick *.tree);;All Files (*)</source>
        <translation>Newick (*.nwk *.newick *.tree);;Todos los archivos (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+49"/>
        <source>Save Tree</source>
        <translation>Guardar árbol</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+49"/>
        <source>Could not write %1</source>
        <translation>No se pudo escribir %1</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Save Tree Image</source>
        <translation>Guardar imagen del árbol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png);;PDF (*.pdf)</source>
        <translation>Imagen PNG (*.png);;PDF (*.pdf)</translation>
    </message>
</context>
<context>
    <name>TreeView</name>
    <message>
        <location line="-203"/>
        <source>Click to show the sequence in the alignment</source>
        <translation>Haga clic para mostrar la secuencia en el alineamiento</translation>
    </message>
</context>
<context>
    <name>TrimSettingsDialog</name>
    <message>
        <location filename="../trimsettingsdialog.cpp" line="+12"/>
        <source>Trim Settings</source>
        <translation>Ajustes de recorte</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings.</source>
        <translation>«✂ Recortar por calidad» recorta de una vez los extremos de baja calidad de todas las lecturas con estos ajustes.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott (error limit)</source>
        <translation>Mott (límite de error)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred threshold</source>
        <translation>Umbral Phred</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);
Phred threshold cuts bases below the threshold from both ends</source>
        <translation>Mott conserva el tramo de la lectura con el mejor equilibrio de calidad (algoritmo de Mott modificado);
el umbral Phred corta por ambos extremos las bases por debajo del umbral</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Method:</source>
        <translation>Método:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)</source>
        <translation>Las bases con una probabilidad de error superior a este límite cuentan en contra del tramo conservado (0.05 ≈ Phred 13)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error limit:</source>
        <translation>Límite de error:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Minimum Phred:</source>
        <translation>Phred mínimo:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> bases</source>
        <translation> bases</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no limit</source>
        <translation>sin límite</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads that would become shorter are not trimmed; they are listed in the status bar</source>
        <translation>Las lecturas que quedarían más cortas no se recortan; se indican en la barra de estado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep reads whole if shorter than:</source>
        <translation>No recortar lecturas más cortas que:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim reads when loading</source>
        <translation>Recortar lecturas al cargarlas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New reads are trimmed with these settings before they are aligned (one Undo step with the loading)</source>
        <translation>Las lecturas nuevas se recortan con estos ajustes antes de alinearlas (un solo paso de deshacer junto con la carga)</translation>
    </message>
</context>
<context>
    <name>VirtualGelDialog</name>
    <message>
        <location filename="../virtualgel.cpp" line="+39"/>
        <source>Virtual Gel — restriction digest</source>
        <translation>Gel virtual — digestión de restricción</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Select enzymes (up to %3):</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Elija enzimas (hasta %3):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter enzymes…</source>
        <translation>Filtrar enzimas…</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>%1  (%n cut(s))</source>
        <translation>
            <numerusform>%1  (%n corte)</numerusform>
            <numerusform>%1  (%n cortes)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Circular molecule (plasmid)</source>
        <translation>Molécula circular (plásmido)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add undigested lane</source>
        <translation>Añadir carril sin digerir</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Save gel as PNG…</source>
        <translation>Guardar el gel como PNG…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save gel image</source>
        <translation>Guardar imagen del gel</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Virtual Gel</source>
        <translation>Gel virtual</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not save:
%1</source>
        <translation>No se pudo guardar:
%1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Uncut</source>
        <translation>Sin digerir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncut: %1 bp
</source>
        <translation>Sin digerir: %1 bp
</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%1 (%n cut(s) at %2): %3 bp
</source>
        <translation>
            <numerusform>%1 (%n corte en %2): %3 bp
</numerusform>
            <numerusform>%1 (%n cortes en %2): %3 bp
</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Only the first %1 selected enzymes are shown.</source>
        <translation>Solo se muestran las primeras %1 enzimas seleccionadas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select one or more enzymes in the list.</source>
        <translation>Seleccione una o más enzimas de la lista.</translation>
    </message>
</context>
</TS>
