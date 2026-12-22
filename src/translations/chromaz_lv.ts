<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="lv">
<context>
    <name>Ab1Parser</name>
    <message>
        <location filename="../ab1parser.cpp" line="+101"/>
        <source>Failed to open SCF file</source>
        <translation>Neizdevās atvērt SCF failu</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Invalid SCF format</source>
        <translation>Nederīgs SCF formāts</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Unsupported SCF sample size</source>
        <translation>Neatbalstīts SCF parauga lielums</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Corrupt SCF header</source>
        <translation>Bojāta SCF galvene</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Truncated SCF samples</source>
        <translation>SCF mērījumi ir nepilnīgi</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Truncated SCF bases</source>
        <translation>SCF bāzes ir nepilnīgas</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>SCF contains no bases</source>
        <translation>SCF failā nav bāzu</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to open file</source>
        <translation>Neizdevās atvērt failu</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Corrupt ABIF directory</source>
        <translation>Bojāts ABIF katalogs</translation>
    </message>
    <message>
        <location line="+109"/>
        <source>No sequence found in AB1 file</source>
        <translation>AB1 failā nav atrasta sekvence</translation>
    </message>
</context>
<context>
    <name>AlignJob</name>
    <message>
        <location filename="../alignjob.cpp" line="+35"/>
        <source>Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), a shorter reference, or fewer threads.</source>
        <translation>Izlīdzināšanai nepietiek atmiņas. Izmantojiet algoritmu Wavefront (WFA), Bowtie 2 vai minimap2 (tiem vajadzīga ielādēta atsauce), īsāku atsauci vai mazāk pavedienu.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location line="+568"/>
        <source>Alignment failed: %1</source>
        <translation>Izlīdzināšana neizdevās: %1</translation>
    </message>
    <message>
        <location line="-533"/>
        <source>The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.</source>
        <translation>Algoritmam %1 šeit vajag ap %2 atmiņas viena nolasījuma izlīdzināšanai (atsauce %3 bp, garākais nolasījums %4 bp) — vairāk nekā robeža %5. Izmantojiet algoritmu Wavefront (WFA), Bowtie 2 vai minimap2 (tiem vajadzīga ielādēta atsauce) vai īsāku atsauci.</translation>
    </message>
    <message>
        <location line="+221"/>
        <source>%1 aligns reads to a reference sequence: load one first (Load Reference).</source>
        <translation>%1 izlīdzina nolasījumus pret atsauces sekvenci: vispirms ielādējiet to («Ielādēt atsauci»).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.</source>
        <translation>%1 nav atrasts. Instalējiet to (Izlīdzināšana → Ārējās programmas…) vai izvēlieties citu algoritmu.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.</source>
        <translation>minimap2 %1 ir pārāk vecs: vajadzīga versija 2.%2 vai jaunāka — atjauniniet minimap2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unknown version)</source>
        <translation>(versija nav zināma)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The %1 preset needs minimap2 2.%2 or later (installed: %3).</source>
        <translation>Iestatījumam %1 vajag minimap2 2.%2 vai jaunāku (instalēts: %3).</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>%1 failed.</source>
        <translation>%1: kļūda.</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>%1: %2 aligned, %3 not aligned</source>
        <translation>%1: izlīdzināti %2, neizlīdzināti %3</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n long read(s) clipped at the reference ends</source>
        <translation>
            <numerusform>; %n garš nolasījums apgriezts atsauces galos</numerusform>
            <numerusform>; %n gari nolasījumi apgriezti atsauces galos</numerusform>
            <numerusform>; %n garu nolasījumu apgriezts atsauces galos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Alignment failed.</source>
        <translation>Izlīdzināšana neizdevās.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Choosing seed orientation</source>
        <translation>Izvēlas sākuma nolasījuma orientāciju</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>threads limited to %1 to fit the memory budget</source>
        <translation>pavedienu skaits ierobežots līdz %1, lai pietiktu atmiņas</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Progressive multiple alignment</source>
        <translation>Progresīvā vairākkārtējā izlīdzināšana</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The progressive multiple alignment failed.</source>
        <translation>Progresīvā vairākkārtējā izlīdzināšana neizdevās.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Aligning reads</source>
        <translation>Izlīdzina nolasījumus</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Refining consensus (round %1)</source>
        <translation>Precizē konsensu (%1. kārta)</translation>
    </message>
    <message numerus="yes">
        <location line="+46"/>
        <source>Contig %1, %n read(s) left: %2</source>
        <translation>
            <numerusform>Kontigs %1, atlicis %n lasījums: %2</numerusform>
            <numerusform>Kontigs %1, atlikuši %n lasījumi: %2</numerusform>
            <numerusform>Kontigs %1, atlikuši %n lasījumu: %2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BookmarksTab</name>
    <message>
        <location filename="../bookmarkstab.cpp" line="+23"/>
        <source>Delete</source>
        <translation>Dzēst</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete the selected bookmarks (Delete)</source>
        <translation>Dzēst atlasītās grāmatzīmes (Delete)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Position</source>
        <translation>Pozīcija</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Garums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Piezīme</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>With a user reference a bookmark follows its reference positions after re-alignment; with the automatic contig it stays in its column and may move. Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.</source>
        <translation>Ar lietotāja atsauci grāmatzīme pēc atkārtotas izlīdzināšanas seko savām atsauces pozīcijām; ar automātisko kontigu tā paliek savā kolonnā un var pārvietoties. Ctrl+B — iestatīt vai noņemt, F2 — piezīme, Ctrl+Alt+→ / ← — nākamā un iepriekšējā.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No bookmarks (Ctrl+B sets one on the selection)</source>
        <translation>Grāmatzīmju nav (Ctrl+B iestata to atlasē)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n bookmark(s)</source>
        <translation>
            <numerusform>%n grāmatzīme</numerusform>
            <numerusform>%n grāmatzīmes</numerusform>
            <numerusform>%n grāmatzīmju</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>Bowtie2</name>
    <message>
        <location filename="../bowtie2.cpp" line="+86"/>
        <source>Bowtie 2 was not found (bowtie2-align-s and bowtie2-build-s).</source>
        <translation>Bowtie 2 nav atrasts (bowtie2-align-s un bowtie2-build-s).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not create a temporary folder for Bowtie 2: %1</source>
        <translation>Neizdevās izveidot pagaidu mapi programmai Bowtie 2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2: building index</source>
        <translation>Bowtie 2: veido indeksu</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bowtie 2: aligning reads</source>
        <translation>Bowtie 2: izlīdzina nolasījumus</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2 did not write its result (%1).</source>
        <translation>Bowtie 2 neierakstīja rezultātu (%1).</translation>
    </message>
</context>
<context>
    <name>ContigWidget</name>
    <message>
        <location filename="../contigwidget.cpp" line="+101"/>
        <source>sequence is too short</source>
        <translation>sekvence ir pārāk īsa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>only unambiguous A/C/G/T bases are supported</source>
        <translation>atbalstītas tikai viennozīmīgas bāzes A/C/G/T</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>primer concentration is not set</source>
        <translation>nav norādīta praimera koncentrācija</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>salt concentration is not set</source>
        <translation>nav norādīta sāls koncentrācija</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unsupported dinucleotide</source>
        <translation>neatbalstīts dinukleotīds</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>thermodynamic model is not applicable</source>
        <translation>termodinamiskais modelis nav piemērojams</translation>
    </message>
    <message>
        <location line="+413"/>
        <source>Restriction Enzymes</source>
        <translation>Restrikcijas enzīmi</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No restriction enzymes loaded in database.</source>
        <translation>Datubāzē nav ielādētu restrikcijas enzīmu.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select Restriction Enzymes to Display</source>
        <translation>Izvēlēties rādāmos restrikcijas enzīmus</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Filter:</source>
        <translation>🔍 Filtrs:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)...</source>
        <translation>Ievadiet enzīma nosaukumu vai sinonīmu (piem., EcoRI, PsiI, BamHI)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> Count sites in:</source>
        <translation> Skaitīt vietas:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+3062"/>
        <location line="+1388"/>
        <source>Consensus</source>
        <translation>Konsenss</translation>
    </message>
    <message>
        <location line="-4449"/>
        <location line="+4449"/>
        <location line="+552"/>
        <source>Reference</source>
        <translation>Atsauce</translation>
    </message>
    <message>
        <location line="-4996"/>
        <source>Enzyme</source>
        <translation>Enzīms</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Site</source>
        <translation>Vieta</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites</source>
        <translation>Vietas</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Selected: &lt;b&gt;%1&lt;/b&gt; / %2 enzymes</source>
        <translation>Atlasīti: &lt;b&gt;%1&lt;/b&gt; no %2 enzīmiem</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Check All</source>
        <translation>Atzīmēt visus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncheck All</source>
        <translation>Noņemt visas atzīmes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Invert</source>
        <translation>Apgriezt atlasi</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Unique cutters</source>
        <translation>Griež vienreiz</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Two cutters</source>
        <translation>Griež divreiz</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Non-cutters</source>
        <translation>Negriež</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Site ≥ 6 bp</source>
        <translation>Vieta ≥ 6 bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)</source>
        <translation>Paturēt tikai atzīmētos enzīmus, kuru vietā ir vismaz 6 noteiktas bāzes (pēc «Griež vienreiz»: vienreiz griezoši enzīmi ar 6+ vietu)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set:</source>
        <translation>Kopa:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>— choose a saved set —</source>
        <translation>— izvēlieties saglabātu kopu —</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save as...</source>
        <translation>Saglabāt kā...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Dzēst</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save Enzyme Set</source>
        <translation>Saglabāt enzīmu kopu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name of the set:</source>
        <translation>Kopas nosaukums:</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Apply</source>
        <translation>Lietot</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1052"/>
        <source>Cancel</source>
        <translation>Atcelt</translation>
    </message>
    <message>
        <location line="-422"/>
        <source>selected ORF</source>
        <translation>atlasītais ORF</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Sequence &amp; Protein Properties</source>
        <translation>Sekvences un proteīna īpašības</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Length:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC Content:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT Content:&lt;/b&gt; %3%</source>
        <translation>&lt;b&gt;Garums:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC saturs:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT saturs:&lt;/b&gt; %3%</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tm, Wallace rule:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); intended for &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC formula:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)&lt;/span&gt;</source>
        <translation>&lt;b&gt;Tm pēc Volesa likuma:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); paredzēts &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm pēc GC formulas:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; paredzēts ≥ 14 nt)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amount</source>
        <translation>Daudzums</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (sintētisks oligonukleotīds)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-fosfāts</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-trifosfāts (transkribēta RNS)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧮 Open in Calculators</source>
        <translation>🧮 Atvērt kalkulatoros</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)</source>
        <translation>Atvērt laboratorijas kalkulatorus ar šo sekvenci (atšķaidīšana, ligēšana, salikšana, absorbcija…)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>5&apos; end:</source>
        <translation>5&apos; gals:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Not available: the selection has characters other than IUPAC nucleotide codes.</source>
        <translation>Nav pieejams: atlasē ir rakstzīmes, kas nav IUPAC nukleotīdu kodi.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Molecular weight:&lt;/b&gt; single strand %1 g/mol, double strand %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</source>
        <translation>&lt;b&gt;Molekulmasa:&lt;/b&gt; viena ķēde %1 g/mol, dubultķēde %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (viena ķēde, pēc bāzu sastāva): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)</source>
        <translation>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 kopijas (viena ķēde); %3 pmol = %4 kopijas (dubultķēde)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Nucleotide Sequence (with 1-based coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Nukleotīdu sekvence (koordinātas no 1):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations</source>
        <translation>Tm pēc tuvāko kaimiņu metodes (SantaLucia 1998): ievadiet sāls un praimera koncentrāciju</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Na⁺ / K⁺ concentration:</source>
        <translation>Na⁺ / K⁺ koncentrācija:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺ concentration (optional):</source>
        <translation>Mg²⁺ koncentrācija (nav obligāta):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer concentration:</source>
        <translation>Praimera koncentrācija:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate.</source>
        <translation>Lai aprēķinātu, ievadiet Na⁺ (vai Mg²⁺) un praimera koncentrāciju.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not available: %1</source>
        <translation>Nav pieejams: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;br&gt;&lt;i&gt;Self-complementary sequence (symmetry correction applied).&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Pašpapildinoša sekvence (piemērota simetrijas korekcija).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;br&gt;&lt;i&gt;The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Tuvāko kaimiņu modelis ir uzticams oligonukleotīdiem līdz apmēram 60 nt.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Tm (nearest-neighbor): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Monovalent-equivalent cation concentration: %5 mM%6</source>
        <translation>&lt;b&gt;Tm (tuvākie kaimiņi): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (ar sāls korekciju), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Vienvērtīgo katjonu ekvivalentā koncentrācija: %5 mM%6</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>&lt;b&gt;GC Content Profile&lt;/b&gt; (Sliding window: %1 bp, baseline: 50%):</source>
        <translation>&lt;b&gt;GC satura profils&lt;/b&gt; (slīdošais logs: %1 bp, bāzes līnija: 50%):</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🧬 Nucleotide Properties</source>
        <translation>🧬 Nukleotīdu īpašības</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Translated Length:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molecular Weight:&lt;/b&gt; %2 Da (~%3 kDa)</source>
        <translation>&lt;b&gt;Translētais garums:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molekulmasa:&lt;/b&gt; %2 Da (~%3 kDa)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Charge at pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK values, as ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) with all Cys in cystines, %4 with all Cys reduced &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)&lt;/span&gt;</source>
        <translation>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Lādiņš pie pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK vērtības, kā ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm), ja visi Cys ir cistīnos, %4, ja visi Cys reducēti &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cistīns 125; Pace et al. 1995)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;br&gt;&lt;b&gt;Composition:&lt;/b&gt; </source>
        <translation>&lt;br&gt;&lt;b&gt;Sastāvs:&lt;/b&gt; </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Protein Sequence (%1, N- to C-terminus, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Proteīna sekvence (%1, no N- līdz C-galam, ar koordinātām):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Translated Protein Sequence (Frame +1, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Translētā proteīna sekvence (rāmis +1, ar koordinātām):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Kyte-Doolittle Hydrophobicity Profile&lt;/b&gt; (Window: %1 aa, neutral: 0.0):</source>
        <translation>&lt;b&gt;Kaita–Dulitla hidrofobitātes profils&lt;/b&gt; (logs: %1 aa, neitrāls: 0.0):</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▲ Hydrophobic</source>
        <translation>▲ Hidrofobs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>▼ Hydrophilic</source>
        <translation>▼ Hidrofils</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧪 Protein Properties (%1)</source>
        <translation>🧪 Proteīna īpašības (%1)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🧪 Protein Properties (Frame +1)</source>
        <translation>🧪 Proteīna īpašības (rāmis +1)</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped</source>
        <translation>GenBank: pārnestas %1 atsauces anotācijas, izlaistas %2, ko konsenss sedz tikai daļēji</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>GenBank: %1 reference features transferred</source>
        <translation>GenBank: pārnestas %1 atsauces anotācijas</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export GenBank File</source>
        <translation>Eksportēt GenBank failu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GenBank Files (*.gb *.gbk);;All Files (*)</source>
        <translation>GenBank faili (*.gb *.gbk);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export GenBank</source>
        <translation>Eksportēt GenBank</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>Nekas netika eksportēts: nav konsensa sekvences vai failu neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print &amp; Export Alignment Report</source>
        <translation>Drukāt un eksportēt izlīdzinājuma atskaiti</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Output Target</source>
        <translation>Izvades mērķis</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as PDF Document (*.pdf)</source>
        <translation>Saglabāt kā PDF dokumentu (*.pdf)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send to System / Physical Printer</source>
        <translation>Sūtīt uz sistēmas / fizisko printeri</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+3799"/>
        <source>Browse...</source>
        <translation>Pārlūkot...</translation>
    </message>
    <message>
        <location line="-3791"/>
        <location line="+82"/>
        <location line="+5"/>
        <source>Export PDF Report</source>
        <translation>Eksportēt PDF atskaiti</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>PDF Files (*.pdf)</source>
        <translation>PDF faili (*.pdf)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Included Content</source>
        <translation>Iekļautais saturs</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Print chromatogram peak curves (Traces)</source>
        <translation>Drukāt hromatogrammu pīķu līknes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print Phred quality bars</source>
        <translation>Drukāt Phred kvalitātes joslas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print translated amino acid frames (ORF A &amp;&amp; B)</source>
        <translation>Drukāt translētos aminoskābju rāmjus (ORF A un B)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Reference sequence</source>
        <translation>Iekļaut atsauces sekvenci</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Consensus sequence</source>
        <translation>Iekļaut konsensa sekvenci</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bases per line / block:</source>
        <translation>Bāzes rindā / blokā:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Full Report (Traces + ORFs)</source>
        <translation>Pilna atskaite (hromatogrammas un ORF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequences Only (Compact)</source>
        <translation>Tikai sekvences (kompakti)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Print / Export</source>
        <translation>Drukāt / eksportēt</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a file name for the PDF report.</source>
        <translation>Ievadiet PDF atskaites faila nosaukumu.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The PDF report could not be written to:
</source>
        <translation>PDF atskaiti neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
Check that the folder exists and is writable, and that the file is not open in another program.</source>
        <translation>
Pārbaudiet, vai mape eksistē un tajā var rakstīt un vai fails nav atvērts citā programmā.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Export Completed</source>
        <translation>Eksports pabeigts</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>PDF report successfully generated:
</source>
        <translation>PDF atskaite izveidota:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print</source>
        <translation>Drukāt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The report could not be sent to the printer.</source>
        <translation>Atskaiti neizdevās nosūtīt uz printeri.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Block %1 (Bases %2 - %3)</source>
        <translation>Bloks %1 (bāzes %2 - %3)</translation>
    </message>
    <message>
        <location line="+312"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, kļūdu robeža %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred &lt; %1</source>
        <translation>Phred &lt; %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quality trimming (%1): %2 of %3 reads trimmed</source>
        <translation>Apgriešana pēc kvalitātes (%1): apgriezti %2 no %3 nolasījumiem</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>; kept whole (would be shorter than %1 bases): %2</source>
        <translation>; atstāti veseli (kļūtu īsāki par %1 bāzēm): %2</translation>
    </message>
    <message>
        <location line="+180"/>
        <source>The file could not be opened for writing: %1</source>
        <translation>Failu neizdevās atvērt rakstīšanai: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The project is too large to save: %1 MB of data, the limit is %2 MB. Remove some reads (for example, those not included in the contig) and try again.</source>
        <translation>Projekts ir pārāk liels saglabāšanai: %1 MB datu, robeža ir %2 MB. Noņemiet dažus nolasījumus (piemēram, kontigā neiekļautos) un mēģiniet vēlreiz.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The project data could not be compressed within the size limit.</source>
        <translation>Projekta datus neizdevās saspiest pieļaujamajā izmērā.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Writing failed: %1</source>
        <translation>Rakstīšana neizdevās: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be saved: %1</source>
        <translation>Failu neizdevās saglabāt: %1</translation>
    </message>
    <message>
        <location line="+460"/>
        <source> · PH: %1</source>
        <translation> · PH: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: low Q (%1)</source>
        <translation> · PH: zema Q (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: outside region</source>
        <translation> · PH: ārpus apgabala</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: no trace</source>
        <translation> · PH: nav hromatogrammas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: not aligned</source>
        <translation> · PH: nav izlīdzināts</translation>
    </message>
    <message>
        <location line="+698"/>
        <location line="+4"/>
        <location line="+17"/>
        <source>Virtual Gel</source>
        <translation>Virtuālais gēls</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>There is no consensus sequence yet. Open and align reads first.</source>
        <translation>Konsensa sekvences vēl nav. Vispirms atveriet un izlīdziniet nolasījumus.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No restriction enzymes loaded in the database.</source>
        <translation>Datubāzē nav ielādētu restrikcijas enzīmu.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>None of the loaded enzymes cuts the consensus sequence.</source>
        <translation>Neviens no ielādētajiem enzīmiem negriež konsensa sekvenci.</translation>
    </message>
    <message>
        <location line="+352"/>
        <source>%1 %2 aa%3</source>
        <translation>%1 %2 aa%3</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>, partial</source>
        <translation>, nepilnīgs</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⛔ Sequences below not included in contig (Identity &lt; %1%)</source>
        <translation>⛔ Zemāk esošās sekvences nav iekļautas kontigā (identitāte &lt; %1%)</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>CONTIG (Auto):</source>
        <translation>KONTIGS (auto):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>REF (FASTA):</source>
        <translation>ATSAUCE (FASTA):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>CONSENSUS:</source>
        <translation>KONSENSS:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>FEATURES:</source>
        <translation>ANOTĀCIJAS:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PRIMERS:</source>
        <translation>PRAIMERI:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>ORFs (ref):</source>
        <translation>ORF (ats.):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ORFs (cons):</source>
        <translation>ORF (kons.):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ORF %1 %2%3:</source>
        <translation>ORF %1 %2%3:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>not aligned</source>
        <translation>nav izlīdzināts</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Not aligned to the reference (placed without gaps at its start)</source>
        <translation>Nav izlīdzināts pret atsauci (novietots bez robiem tās sākumā)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Identity %1%%2</source>
        <translation>Identitāte %1%%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, reverse complement</source>
        <translation>, reversais komplements</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not included in the contig</source>
        <translation>Nav iekļauts kontigā</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 bases beyond the reference end were clipped</source>
        <translation>Apgrieztas %1 bāzes aiz atsauces beigām</translation>
    </message>
    <message>
        <location line="+289"/>
        <source>Copy Selection as Image</source>
        <translation>Kopēt atlasi kā attēlu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is too large to copy as an image at this zoom level.
Zoom out or select fewer columns and try again.</source>
        <translation>Atlase ir pārāk liela, lai pie šī mēroga to kopētu kā attēlu.
Samaziniet mērogu vai atlasiet mazāk kolonnu un mēģiniet vēlreiz.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Select Feature</source>
        <translation>Atlasīt anotāciju</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Feature Sequence</source>
        <translation>📋 Kopēt anotācijas sekvenci</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧪 Translate Feature</source>
        <translation>🧪 Translēt anotāciju</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>▭ Select Whole Sequence (Ctrl+A)</source>
        <translation>▭ Atlasīt visu secību (Ctrl+A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Copy Sequence (Ctrl+C)</source>
        <translation>📋 Kopēt sekvenci (Ctrl+C)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Kopēt atlasi kā attēlu</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Eksportēt atlasi kā PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Eksportēt atlasi kā PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Send to NCBI BLASTp</source>
        <translation>🔍 Sūtīt uz NCBI BLASTp</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔍 Send to NCBI BLASTn</source>
        <translation>🔍 Sūtīt uz NCBI BLASTn</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📊 Sequence &amp;&amp; Protein Properties</source>
        <translation>📊 Sekvences un proteīna īpašības</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Veidot praimerus...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔊 Read Sequence Aloud</source>
        <translation>🔊 Lasīt sekvenci skaļi</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🔇 Stop Reading</source>
        <translation>🔇 Pārtraukt lasīšanu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🎙 Voice</source>
        <translation>🎙 Balss</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>⏱ Speech Speed</source>
        <translation>⏱ Runas ātrums</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (ļoti lēni)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (lēni)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (parasti)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (ātri)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (ātrāk)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (ļoti ātri)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (divreiz ātrāk)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF atskaite / drukāt...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Eksportēt GenBank ar anotācijām (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>👁 Hide Restriction Sites</source>
        <translation>👁 Slēpt restrikcijas vietas</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>👁 Show Restriction Sites</source>
        <translation>👁 Rādīt restrikcijas vietas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Select Enzymes to Display...</source>
        <translation>⚙ Izvēlēties rādāmos enzīmus...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Virtuālais gēls...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✂️ Trim Vector Primers (M13/T7/SP6)</source>
        <translation>✂️ Apgriezt vektora praimerus (M13/T7/SP6)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🔄 Revert to Forward Strand</source>
        <translation>🔄 Atgriezt tiešo ķēdi</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔄 Convert to Reverse Complement</source>
        <translation>🔄 Pārvērst reversajā komplementā</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>❌ Delete Track</source>
        <translation>❌ Dzēst celiņu</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>%1%2%3 (%4 strand), %5 bp</source>
        <translation>%1%2%3 (%4 ķēde), %5 bp</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>feature %1</source>
        <translation>anotācija %1</translation>
    </message>
    <message>
        <location line="+230"/>
        <source>5&apos;-%1-3&apos; (%2 nt)</source>
        <translation>5&apos;-%1-3&apos; (%2 nt)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 %2..%3, %4 strand</source>
        <translation>%1 %2..%3, %4 ķēde</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exact match</source>
        <translation>Precīza sakritība</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n mismatch(es)</source>
        <translation>
            <numerusform>%n nesakritība</numerusform>
            <numerusform>%n nesakritības</numerusform>
            <numerusform>%n nesakritību</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</source>
        <translation>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, praimeris %4 nM)</translation>
    </message>
    <message>
        <location line="+114"/>
        <source>ORF %1 on the reference
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 atsaucē
%2..%3 (%4 ķēde)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ORF %1 on the consensus
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 konsensā
%2..%3 (%4 ķēde)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>, partial (no stop codon before the end)</source>
        <translation>, nepilnīgs (pirms beigām nav stopkodona)</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Enter a position, a column (c1234) or a feature name.</source>
        <translation>Ievadiet pozīciju, kolonnu (c1234) vai anotācijas nosaukumu.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Column %1 is outside the alignment (1–%2).</source>
        <translation>Kolonna %1 ir ārpus izlīdzinājuma (1–%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Position %1 is outside the reference (1–%2).</source>
        <translation>Pozīcija %1 ir ārpus atsauces (1–%2).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position %1 is outside the consensus (1–%2).</source>
        <translation>Pozīcija %1 ir ārpus konsensa (1–%2).</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>«%1» is neither a position nor a feature of the reference.</source>
        <translation>«%1» nav ne atsauces pozīcija, ne anotācija.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Ref %1..%2</source>
        <translation>Ats. %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref %1</source>
        <translation>Ats. %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>col %1..%2</source>
        <translation>kol. %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>col %1</source>
        <translation>kol. %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bookmark added: %1</source>
        <translation>Grāmatzīme pievienota: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Bookmark removed: %1</source>
        <translation>Grāmatzīme noņemta: %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Select a range (or point at a column) to set a bookmark</source>
        <translation>Atlasiet posmu (vai norādiet uz kolonnu), lai iestatītu grāmatzīmi</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>No bookmark here</source>
        <translation>Šeit nav grāmatzīmes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bookmark Note</source>
        <translation>Grāmatzīmes piezīme</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bookmark %1 of %2: %3%4</source>
        <translation>Grāmatzīme %1 no %2: %3%4</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+9"/>
        <source>No bookmarks</source>
        <translation>Grāmatzīmju nav</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1 of %2 reads have no quality values: Q20 written</source>
        <translation>%1 no %2 nolasījumiem nav kvalitātes vērtību: ierakstīts Q20</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>The PDF file could not be opened for writing.</source>
        <translation>PDF failu neizdevās atvērt rakstīšanai.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The image would be %1 × %2 pixels; select fewer columns or zoom out.</source>
        <translation>Attēls būtu %1 × %2 pikseļi; atlasiet mazāk kolonnu vai samaziniet mērogu.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not enough memory for the image.</source>
        <translation>Attēlam nepietiek atmiņas.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The PNG file could not be written.</source>
        <translation>PNG failu neizdevās ierakstīt.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+37"/>
        <source>Export Selection as PDF</source>
        <translation>Eksportēt atlasi kā PDF</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Export Selection as PNG (300 dpi)</source>
        <translation>Eksportēt atlasi kā PNG (300 dpi)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File:</source>
        <translation>Fails:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the selected read (header rows and this read)</source>
        <translation>Tikai atlasītais nolasījums (galvenes rindas un šis nolasījums)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Columns %1–%2</source>
        <translation>Kolonnas %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No selection: the whole alignment</source>
        <translation>Nav atlases: viss izlīdzinājums</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Export Selection as PNG</source>
        <translation>Eksportēt atlasi kā PNG</translation>
    </message>
</context>
<context>
    <name>DifferencesTab</name>
    <message>
        <location filename="../differencestab.cpp" line="+45"/>
        <source>insertion</source>
        <translation>insercija</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletion</source>
        <translation>delēcija</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ambiguous</source>
        <translation>neviennozīmīgs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no coverage</source>
        <translation>nav pārklājuma</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hide no-coverage</source>
        <translation>Slēpt bez pārklājuma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide the regions of the reference that no read covers</source>
        <translation>Slēpt atsauces apgabalus, ko nesedz neviens nolasījums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only in features</source>
        <translation>Tikai anotācijās</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only differences inside the annotated features of the reference</source>
        <translation>Rādīt tikai atšķirības atsauces anotāciju iekšpusē</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export TSV...</source>
        <translation>Eksportēt TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Kopēt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the selected rows (or all shown rows) as tab-separated text</source>
        <translation>Kopēt atlasītās rindas (vai visas rādītās) kā tekstu ar tabulācijām</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Load a reference sequence (🎯 Load Reference Sequence) to see where the consensus differs from it: substitutions, insertions, deletions, ambiguous bases and regions without reads.</source>
        <translation>Ielādējiet atsauces sekvenci (🎯 Ielādēt atsauci...), lai redzētu, kur konsenss no tās atšķiras: aizvietojumi, insercijas, delēcijas, neviennozīmīgas bāzes un apgabali bez nolasījumiem.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Position</source>
        <translation>Pozīcija</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>Tips</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref</source>
        <translation>Ats.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>Konsenss</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Depth</source>
        <translation>Dziļums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support +</source>
        <translation>Atbalsts +</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support −</source>
        <translation>Atbalsts −</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Vid. Q</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cons Q</source>
        <translation>Kons. Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Feature</source>
        <translation>Anotācija</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Effect</source>
        <translation>Efekts</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in forward orientation that show the consensus allele</source>
        <translation>Tiešās orientācijas nolasījumi, kas rāda konsensa alēli</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in reverse orientation that show the consensus allele</source>
        <translation>Pretējās orientācijas nolasījumi, kas rāda konsensa alēli</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mean Phred quality of these bases (deletion: of the neighbouring bases)</source>
        <translation>Šo bāzu vidējā Phred kvalitāte (delēcijai — kaimiņu bāzu)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus quality (the weight of the call minus its strongest rival)</source>
        <translation>Konsensa kvalitāte (izvēlētās bāzes svars mīnus stiprākās konkurentes svars)</translation>
    </message>
    <message numerus="yes">
        <location line="+35"/>
        <source>%n difference(s)</source>
        <translation>
            <numerusform>%n atšķirība</numerusform>
            <numerusform>%n atšķirības</numerusform>
            <numerusform>%n atšķirību</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n uncovered region(s)</source>
        <translation>
            <numerusform>, %n nepārklāts apgabals</numerusform>
            <numerusform>, %n nepārklāti apgabali</numerusform>
            <numerusform>, %n nepārklātu apgabalu</numerusform>
        </translation>
    </message>
    <message>
        <location line="+53"/>
        <source> · %1 shown</source>
        <translation> · rādīti %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+2"/>
        <source>Export Differences</source>
        <translation>Eksportēt atšķirības</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>Failu neizdevās ierakstīt:
%1</translation>
    </message>
</context>
<context>
    <name>ExternalTools</name>
    <message>
        <location filename="../externaltools.cpp" line="+33"/>
        <source>bowtie2-align-s and bowtie2-build-s</source>
        <translation>bowtie2-align-s un bowtie2-build-s</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>primer3_core and its primer3_config folder</source>
        <translation>primer3_core un tā mape primer3_config</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>version 2.%1 or later is needed — update minimap2</source>
        <translation>vajadzīga versija 2.%1 vai jaunāka — atjauniniet minimap2</translation>
    </message>
    <message>
        <location line="+171"/>
        <location line="+22"/>
        <source>Could not read %1: %2</source>
        <translation>Neizdevās nolasīt %1: %2</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Could not read %1</source>
        <translation>Neizdevās nolasīt %1</translation>
    </message>
    <message>
        <location line="-146"/>
        <source>Could not replace %1 (is the program running?)</source>
        <translation>Neizdevās aizstāt %1 (vai programma darbojas?)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not copy %1 to %2</source>
        <translation>Neizdevās kopēt %1 uz %2</translation>
    </message>
    <message>
        <location line="+162"/>
        <source>The downloaded archive does not contain %1.</source>
        <translation>Lejupielādētajā arhīvā nav %1.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The downloaded archive does not contain the folder %1.</source>
        <translation>Lejupielādētajā arhīvā nav mapes %1.</translation>
    </message>
    <message>
        <location line="-177"/>
        <source>Could not create %1</source>
        <translation>Neizdevās izveidot %1</translation>
    </message>
    <message>
        <location line="+196"/>
        <source>No download is available for %1.</source>
        <translation>Programmai %1 nav pieejama lejupielāde.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only https downloads are allowed.</source>
        <translation>Atļautas tikai https lejupielādes.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data folder of ChromaZ is not available.</source>
        <translation>ChromaZ datu mape nav pieejama.</translation>
    </message>
    <message>
        <location line="-45"/>
        <location line="+50"/>
        <source>Could not create a temporary folder: %1</source>
        <translation>Neizdevās izveidot pagaidu mapi: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Downloading %1 %2…</source>
        <translation>Lejupielādē %1 %2…</translation>
    </message>
    <message>
        <location line="-185"/>
        <source>The download failed. Check the internet connection.
%1</source>
        <translation>Lejupielāde neizdevās. Pārbaudiet interneta savienojumu.
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). Download the package in a browser from %1 instead, unpack it and choose its folder with Browse.</source>
        <translation>Lejupielādei vajag Windows programmas curl.exe un tar.exe (Windows 10 versija 1803 vai jaunāka). Lejupielādējiet pakotni pārlūkā no %1, atarhivējiet to un izvēlieties tās mapi ar pogu «Pārlūkot».</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The download needs the curl and tar programs of the system. Install them, or download the package in a browser from %1, unpack it and choose its folder with Browse.</source>
        <translation>Lejupielādei vajag sistēmas programmas curl un tar. Instalējiet tās vai lejupielādējiet pakotni pārlūkā no %1, atarhivējiet to un izvēlieties tās mapi ar pogu «Pārlūkot».</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>The list of plugins could not be read: %1</source>
        <translation>Neizdevās nolasīt spraudņu sarakstu: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>unknown format — a newer version of ChromaZ is needed</source>
        <translation>nezināms formāts — vajag jaunāku ChromaZ versiju</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bad release name</source>
        <translation>nederīgs laidiena nosaukums</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>no %1 package for this system</source>
        <translation>šai sistēmai nav %1 pakotnes</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>bad entry for %1</source>
        <translation>nederīgs ieraksts par %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not in the list</source>
        <translation>%1 nav sarakstā</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Checking the downloaded file…</source>
        <translation>Pārbauda lejupielādēto failu…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). Nothing was installed.</source>
        <translation>Lejupielādētais fails ir bojāts vai nav gaidītais (SHA-256 %1, nevis %2). Nekas netika instalēts.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unpacking…</source>
        <translation>Atarhivē…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not create a temporary folder.</source>
        <translation>Neizdevās izveidot pagaidu mapi.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not unpack the archive.
%1</source>
        <translation>Arhīvu neizdevās atarhivēt.
%1</translation>
    </message>
</context>
<context>
    <name>ExternalToolsDialog</name>
    <message>
        <location filename="../externaltoolsdialog.cpp" line="+21"/>
        <location line="+130"/>
        <source>External Tools</source>
        <translation>Ārējās programmas</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>ChromaZ can run these programs, but does not include them: they are separate third-party software under their own licences.</source>
        <translation>ChromaZ var palaist šīs programmas, bet tās neietver: tās ir atsevišķas trešo pušu programmas ar savām licencēm.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;home page&lt;/a&gt;&lt;/small&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;tīmekļa vietne&lt;/a&gt;&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Reset</source>
        <translation>Atiestatīt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Pārlūkot...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder that contains %1</source>
        <translation>Izvēlēties mapi, kurā ir: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the chosen folder and search the usual places again</source>
        <translation>Aizmirst izvēlēto mapi un atkal meklēt ierastajās vietās</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the ChromaZ data folder. Or choose the folder that contains %1 with Browse.</source>
        <translation>Projekta ChromaZ-plugins būvējums no nemainīta pirmkoda, tiek atarhivēts ChromaZ datu mapē. Vai ar pogu «Pārlūkot» izvēlieties mapi, kurā ir %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Projekta ChromaZ-plugins būvējums no nemainīta pirmkoda. Vai instalējiet ar Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>⬇ Download %1...</source>
        <translation>⬇ Lejupielādēt %1...</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalēt ar Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Projekta ChromaZ-plugins būvējums no nemainīta pirmkoda. Vai instalējiet ar pakotņu pārvaldnieku: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalēt ar pakotņu pārvaldnieku: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Download the %1 plugin for this system from the ChromaZ-plugins project and unpack it into
%2</source>
        <translation>Lejupielādēt %1 spraudni šai sistēmai no projekta ChromaZ-plugins un atarhivēt to mapē
%2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1 is needed for the selected alignment algorithm.&lt;/b&gt;</source>
        <translation>&lt;b&gt;%1 ir vajadzīgs izvēlētajam izlīdzināšanas algoritmam.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Version %1: %2&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Versija %1: %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unknown</source>
        <translation>nav zināma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Installed%1&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Instalēts%1&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> — version %1</source>
        <translation> — versija %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Not found&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Nav atrasts&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 not found</source>
        <translation>Nav atrasts: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Folder with %1</source>
        <translation>Mape ar %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 not found in %2.</source>
        <translation>Mapē %2 nav atrasts: %1.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Download %1</source>
        <translation>Lejupielādēt %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Download</source>
        <translation>Lejupielādēt</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Downloading %1…</source>
        <translation>Lejupielādē %1…</translation>
    </message>
    <message>
        <location line="-66"/>
        <source>Cancel</source>
        <translation>Atcelt</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Cancelling…</source>
        <translation>Atceļ…</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Looking for the latest %1 plugin…</source>
        <translation>Meklē jaunāko %1 spraudni…</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Download %1 %2 (%3 MB)?</source>
        <translation>Lejupielādēt %1 %2 (%3 MB)?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From
%1

%2 is third-party software, not part of ChromaZ, licensed under %3. This build was made by the ChromaZ-plugins project from the unmodified sources, which are published in the same release. It will be put into
%4</source>
        <translation>No
%1

%2 ir trešās puses programmatūra, nav ChromaZ daļa, licence %3. Šo būvējumu izveidoja projekts ChromaZ-plugins no nemainīta pirmkoda, kas publicēts tajā pašā laidienā. Tas tiks ievietots mapē
%4</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>%1 %2 is installed in
%3</source>
        <translation>%1 %2 ir instalēts mapē
%3</translation>
    </message>
</context>
<context>
    <name>GelWidget</name>
    <message>
        <location filename="../virtualgel.cpp" line="+72"/>
        <source>Ladder</source>
        <translation>Marķieris</translation>
    </message>
</context>
<context>
    <name>LabCalcDialog</name>
    <message>
        <location filename="../labcalcdialog.cpp" line="+80"/>
        <source>Lab Calculators</source>
        <translation>Laboratorijas kalkulatori</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Sequence (optional): without it the mass is estimated from the length</source>
        <translation>Sekvence (nav obligāta): bez tās masu novērtē pēc garuma</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sequence:</source>
        <translation>Sekvence:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Used when no sequence is entered</source>
        <translation>Izmanto, ja sekvence nav ievadīta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Length:</source>
        <translation>Garums:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Single-stranded DNA</source>
        <translation>Vienpavediena DNS</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Double-stranded DNA</source>
        <translation>Divpavedienu DNS</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Single-stranded RNA</source>
        <translation>Vienpavediena RNS</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecule:</source>
        <translation>Molekula:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (sintētisks oligonukleotīds)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-fosfāts</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-trifosfāts (transkribēta RNS)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only with a sequence; the estimate from the length assumes 5&apos;-phosphates</source>
        <translation>Tikai ar sekvenci; novērtējums pēc garuma pieņem 5&apos;-fosfātus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5&apos; end:</source>
        <translation>5&apos; gals:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ε260 by base composition (single strands)</source>
        <translation>ε260 pēc bāzu sastāva (vienas ķēdes)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>38 µg per OD (ssDNA; Cavaluzzi &amp; Borer 2004)</source>
        <translation>38 µg uz OD (vpDNS; Cavaluzzi &amp; Borer 2004)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)</source>
        <translation>Vidēji: 50 / 33 / 40 µg uz OD (dpDNS / vpDNS / RNS)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ε260 from the spec sheet</source>
        <translation>ε260 no specifikācijas</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ε260 from the oligonucleotide&apos;s spec sheet (nearest-neighbour values are not calculated here)</source>
        <translation>ε260 no oligonukleotīda specifikācijas (tuvāko kaimiņu vērtības šeit netiek aprēķinātas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ε260 from the spec sheet:</source>
        <translation>ε260 no specifikācijas:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>copies</source>
        <translation>kopijas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert:</source>
        <translation>Pārrēķināt:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with 7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.</source>
        <translation>Masa: nukleozīdu monofosfātu vidējās masas (kā Biopython un Thermo Fisher tabulā «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-trifosfāts: + 2·79.9799; dubultķēde = abas ķēdes; neviennozīmīgas bāzes — vidējais. Pēc garuma: vpDNS 308.95·N + 18.02, dpDNS 617.89·N + 36.03, RNS 321.44·N + 18.02. ε260 pēc sastāva (ATDBio): DNS (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNS ar 7.2·C un 9.9·U. 1 OD = 10⁶/ε nmol; kopijas = ng·10⁻⁹·6.02214076·10²³ / M.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Amount &amp;&amp; Copies</source>
        <translation>Daudzums un kopijas</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Insert : vector molar ratio</source>
        <translation>Ieliktņa : vektora molārā attiecība</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+30"/>
        <source>Vector:</source>
        <translation>Vektors:</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Vector length:</source>
        <translation>Vektora garums:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Insert length:</source>
        <translation>Ieliktņa garums:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+28"/>
        <source>Insert : vector:</source>
        <translation>Ieliktnis : vektors:</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>ng insert = ng vector · (insert length / vector length) · (insert : vector). Use the amounts recommended for your ligase kit.</source>
        <translation>ng ieliktņa = ng vektora · (ieliktņa garums / vektora garums) · (ieliktnis : vektors). Izmantojiet daudzumus, ko iesaka jūsu ligāzes komplekts.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ligation</source>
        <translation>Ligēšana</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fragment</source>
        <translation>Fragments</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (bp)</source>
        <translation>Garums (bp)</translation>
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
        <translation>Vektors</translation>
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
        <translation>Tilpums (µl)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add Fragment</source>
        <translation>Pievienot fragmentu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Noņemt</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the ratio. The defaults are editable numbers, not the recommendations of a particular kit.</source>
        <translation>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); katrs ieliktnis saņem vektora daudzumu × attiecību. Noklusējuma vērtības ir maināmi skaitļi, nevis kāda komplekta ieteikumi.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+395"/>
        <source>Insert %1</source>
        <translation>Ieliktnis %1</translation>
    </message>
    <message>
        <location line="-388"/>
        <source>Assembly</source>
        <translation>Salikšana</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>dsDNA (50 µg/ml per A260)</source>
        <translation>dpDNS (50 µg/ml uz A260)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>RNA (40)</source>
        <translation>RNS (40)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ssDNA (33)</source>
        <translation>vpDNS (33)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>Cits</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33</source>
        <translation>Thermo Fisher atsauces tabulā vpDNS ir 37; NanoDrop programmatūra izmanto 33</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Dilution factor:</source>
        <translation>Atšķaidījuma koeficients:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nucleic acid:</source>
        <translation>Nukleīnskābe:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Factor:</source>
        <translation>Koeficients:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, ≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.</source>
        <translation>Koncentrācija = A260 · koeficients · atšķaidījums (1 cm optiskais ceļš). Tīrība: 260/280 ≈ 1.8 — tīra DNS, ≈ 2.0 — RNS; 260/230 parasti ir 2.0–2.2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Absorbance</source>
        <translation>Absorbcija</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>C1 (stock)</source>
        <translation>C1 (izejas)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V1 (stock volume)</source>
        <translation>V1 (izejas tilpums)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>C2 (final)</source>
        <translation>C2 (galīgā)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V2 (final volume)</source>
        <translation>V2 (galīgais tilpums)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Calculate:</source>
        <translation>Aprēķināt:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.</source>
        <translation>C1·V1 = C2·V2: C1 un C2 vienādās vienībās, V1 un V2 vienādās vienībās.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Concentration:</source>
        <translation>Koncentrācija:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume:</source>
        <translation>Tilpums:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight:</source>
        <translation>Molekulmasa:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).</source>
        <translation>Nosveramā masa: g = M (mol/l) · V (l) · MW (g/mol).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dilution &amp;&amp; Molarity</source>
        <translation>Atšķaidīšana un molaritāte</translation>
    </message>
    <message>
        <location line="+7"/>
        <source> cells/ml per OD</source>
        <translation> šūnas/ml uz OD</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cells per OD600:</source>
        <translation>Šūnas uz OD600:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E. coli: about 8·10⁸ cells/ml at OD600 = 1. The factor is approximate and depends on the spectrophotometer and the strain: calibrate it with plate counts.</source>
        <translation>E. coli: ap 8·10⁸ šūnu/ml pie OD600 = 1. Koeficients ir aptuvens un atkarīgs no spektrofotometra un celma: kalibrējiet to ar koloniju skaitīšanu.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>📋 Copy Results</source>
        <translation>📋 Kopēt rezultātus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the results of this tab as tab-separated text</source>
        <translation>Kopēt šīs cilnes rezultātus kā tekstu ar tabulācijām</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Aizvērt</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The sequence has characters that are not IUPAC nucleotide codes.</source>
        <translation>Sekvencē ir rakstzīmes, kas nav IUPAC nukleotīdu kodi.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length (from the sequence)</source>
        <translation>Garums (pēc sekvences)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Garums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight</source>
        <translation>Molekulmasa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> (estimate)</source>
        <translation> (novērtējums)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ε260 by composition needs the sequence of a single strand; choose another OD260 method.</source>
        <translation>ε260 pēc sastāva vajadzīga vienas ķēdes sekvence; izvēlieties citu OD260 metodi.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>38 µg per OD applies to single-stranded DNA.</source>
        <translation>38 µg uz OD attiecas uz vienpavediena DNS.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter ε260 from the spec sheet.</source>
        <translation>Ievadiet ε260 no specifikācijas.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>For 100 µM, per OD260</source>
        <translation>100 µM šķīdumam, uz OD260</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Mass</source>
        <translation>Masa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Amount</source>
        <translation>Daudzums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copies (molecules)</source>
        <translation>Kopijas (molekulas)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Insert needed</source>
        <translation>Vajadzīgais ieliktnis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vector : insert by mass</source>
        <translation>Vektors : ieliktnis pēc masas</translation>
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
        <translation>%1 pmol %2 µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Total</source>
        <translation>Kopā</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark exactly one fragment as the vector.</source>
        <translation>Atzīmējiet tieši vienu fragmentu kā vektoru.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Concentration</source>
        <translation>Koncentrācija</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (≈ 1.8 pure DNA, ≈ 2.0 RNA)</source>
        <translation>  (≈ 1.8 tīra DNS, ≈ 2.0 RNS)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (usually 2.0–2.2)</source>
        <translation>  (parasti 2.0–2.2)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fill in the other three values (the divisor must not be 0).</source>
        <translation>Aizpildiet pārējās trīs vērtības (dalītājs nedrīkst būt 0).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Weigh</source>
        <translation>Nosvērt</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cells</source>
        <translation>Šūnas</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> per ml</source>
        <translation> uz ml</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../alignjob.cpp" line="-585"/>
        <location filename="../mainwindow.cpp" line="+79"/>
        <source>Overlap (CAP3-style)</source>
        <translation>Pārklāšanās (kā CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Gotoh (Affine)</source>
        <translation>Gotoh (afīna)</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../mainwindow.cpp" line="+3"/>
        <source>Seed &amp; Extend (BLAST-like)</source>
        <translation>Sēkla un paplašināšana (kā BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Banded DP</source>
        <translation>Joslas DP</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../mainwindow.cpp" line="+2"/>
        <source>Clustal-style</source>
        <translation>Kā Clustal</translation>
    </message>
    <message>
        <location filename="../mainwindow.cpp" line="-7"/>
        <source>Overlap (CAP3-style, Sanger default)</source>
        <translation>Pārklāšanās (kā CAP3, noklusējums Sangera nolasījumiem)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Affine-Gap Block (Gotoh)</source>
        <translation>Bloku ar afīniem robiem (Gotoh)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needleman-Wunsch (Global)</source>
        <translation>Needleman-Wunsch (globālā)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Needleman-Wunsch</source>
        <translation>Needleman-Wunsch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smith-Waterman (Local)</source>
        <translation>Smith-Waterman (lokālā)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Smith-Waterman</source>
        <translation>Smith-Waterman</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Seed &amp;&amp; Extend (BLAST-like)</source>
        <translation>Sēkla un paplašināšana (kā BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Banded DP (Global)</source>
        <translation>Joslas DP (globālā)</translation>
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
        <translation>Iebūvētā, kā Clustal</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>Bowtie 2 (reference)</source>
        <translation>Bowtie 2 (pret atsauci)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>minimap2 (reference)</source>
        <translation>minimap2 (pret atsauci)</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>from %1</source>
        <translation>no %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+1624"/>
        <source>ChromaZ — Sanger Alignment &amp; Contig Editor</source>
        <translation>ChromaZ — Sangera izlīdzināšana un kontigu redaktors</translation>
    </message>
    <message>
        <location line="-1594"/>
        <source>Match %1 of %2</source>
        <translation>Sakritība %1 no %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>Sakritību nav</translation>
    </message>
    <message>
        <location line="+38"/>
        <location line="+1740"/>
        <source>Cancel</source>
        <translation>Atcelt</translation>
    </message>
    <message>
        <location line="-1733"/>
        <source>Aligning…</source>
        <translation>Izlīdzina…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment cancelled</source>
        <translation>Izlīdzināšana atcelta</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> · alignment cancelled</source>
        <translation> · izlīdzināšana atcelta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · alignment complete</source>
        <translation> · izlīdzināšana pabeigta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment complete</source>
        <translation>Izlīdzināšana pabeigta</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Alignment complete: </source>
        <translation>Izlīdzināšana pabeigta: </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Alignment failed</source>
        <translation>Izlīdzināšana neizdevās</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment</source>
        <translation>Izlīdzināšana</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Session autosaved</source>
        <translation>Sesija saglabāta automātiski</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Autosave failed: </source>
        <translation>Automātiskā saglabāšana neizdevās: </translation>
    </message>
    <message>
        <location line="+282"/>
        <source>📂 Open Sequencing Files...</source>
        <translation>📂 Atvērt failus...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Load Reference Sequence...</source>
        <translation>🎯 Ielādēt atsauci...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT</source>
        <translation>Iestatīt savu atsauces sekvenci no FASTA/GenBank/SnapGene/TXT</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🗑 Clear Workspace</source>
        <translation>🗑 Notīrīt visu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all loaded tracks and sequences, reset workspace</source>
        <translation>Noņemt visus ielādētos celiņus un sekvences, atiestatīt darba vietu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📁 Open Project (.ChromaZ)...</source>
        <translation>📁 Atvērt projektu (.ChromaZ)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project (.ChromaZ)</source>
        <translation>💾 Saglabāt projektu (.ChromaZ)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Consensus FASTA...</source>
        <translation>📄 Eksportēt konsensu FASTA...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export Consensus FASTA</source>
        <translation>Eksportēt konsensu FASTA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export FASTA</source>
        <translation>Eksportēt FASTA</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1675"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>Nekas netika eksportēts: nav konsensa sekvences vai failu neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="-1672"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Eksportēt GenBank ar anotācijām (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖼 Export View PNG...</source>
        <translation>🖼 Eksportēt skatu PNG...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View Image</source>
        <translation>Eksportēt skata attēlu</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View PNG</source>
        <translation>Eksportēt skatu PNG</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The view could not be exported (the image may be too large — zoom out and try again):
</source>
        <translation>Skatu neizdevās eksportēt (attēls varētu būt pārāk liels — samaziniet mērogu un mēģiniet vēlreiz):
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧬 Export Aligned Reads (gapped FASTA)...</source>
        <translation>🧬 Eksportēt izlīdzinātos nolasījumus (FASTA ar robiem)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTA)...</source>
        <translation>📄 Eksportēt nolasījumus (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTQ)...</source>
        <translation>📄 Eksportēt nolasījumus (FASTQ)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Consensus (FASTQ)...</source>
        <translation>📄 Eksportēt konsensu (FASTQ)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The consensus without gaps, with the quality of each base (quality-weighted consensus)</source>
        <translation>Konsenss bez robiem, ar katras bāzes kvalitāti (konsenss ar kvalitātes svaru)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📈 Export Edited Trace (SCF)...</source>
        <translation>📈 Eksportēt rediģēto hromatogrammu (SCF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected read (or all reads into a folder) as SCF v3 with the edits and trimming</source>
        <translation>Atlasītais nolasījums (vai visi nolasījumi mapē) kā SCF v3 ar labojumiem un apgriešanu</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Eksportēt atlasi kā PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected columns (or the whole alignment) as a vector PDF</source>
        <translation>Atlasītās kolonnas (vai viss izlīdzinājums) kā vektoru PDF</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Eksportēt atlasi kā PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF atskaite / drukāt...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>❌ Exit</source>
        <translation>❌ Iziet</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↩ Undo</source>
        <translation>↩ Atsaukt</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>↪ Redo</source>
        <translation>↪ Atkārtot</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📋 Copy Sequence</source>
        <translation>📋 Kopēt sekvenci</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>▭ Select Whole Sequence</source>
        <translation>▭ Atlasīt visu secību</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select the whole read, consensus or reference with the selection (without a selection, the consensus)</source>
        <translation>Atlasīt visu lasījumu, konsensu vai references secību, kurā ir atlase (bez atlases — konsensu)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Kopēt atlasi kā attēlu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Find Sequence...</source>
        <translation>🔍 Meklēt sekvenci...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>◀ Find</source>
        <translation>◀ Meklēt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find previous occurrence</source>
        <translation>Meklēt iepriekšējo gadījumu</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match IUPAC codes</source>
        <translation>Ņemt vērā IUPAC kodus</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Codes such as R, Y or N in the query match the bases they stand for</source>
        <translation>Kodi kā R, Y vai N meklējumā atbilst bāzēm, ko tie apzīmē</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein (translated)</source>
        <translation>Proteīns (translēts)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)</source>
        <translation>Meklēt aminoskābju sekvenci atsauces un konsensa sešos rāmjos (X — jebkura aminoskābe)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mismatches: %1</source>
        <translation>Nesakritības: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>⤵ Go to...</source>
        <translation>⤵ Pāriet uz...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)</source>
        <translation>Pāriet uz atsauces (vai konsensa) pozīciju, kolonnu (c1234) vai anotāciju (Ctrl+G)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔖 Bookmark</source>
        <translation>🔖 Grāmatzīme</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)</source>
        <translation>Iestatīt vai noņemt grāmatzīmi atlasē vai kolonnā zem kursora (Ctrl+B)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📝 Edit Bookmark Note...</source>
        <translation>📝 Rediģēt grāmatzīmes piezīmi...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next Bookmark</source>
        <translation>Nākamā grāmatzīme</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Previous Bookmark</source>
        <translation>Iepriekšējā grāmatzīme</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔖 Bookmarks Tab</source>
        <translation>🔖 Cilne «Grāmatzīmes»</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find ▶</source>
        <translation>Meklēt ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next occurrence</source>
        <translation>Meklēt nākamo gadījumu</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SNP ▶</source>
        <translation>SNP ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to next Single Nucleotide Polymorphism</source>
        <translation>Pāriet uz nākamo viena nukleotīda polimorfismu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>◀ SNP</source>
        <translation>◀ SNP</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to previous Single Nucleotide Polymorphism</source>
        <translation>Pāriet uz iepriekšējo viena nukleotīda polimorfismu</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔵 Point Heteroplasmy (Double Peaks)</source>
        <translation>🔵 Punktveida heteroplazmija (dubultpīķi)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🔵 Heteroplasmy</source>
        <translation>🔵 Heteroplazmija</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan (PHFinder method); the arrow opens settings and the report</source>
        <translation>Atrast hromatogrammās dubultpīķus (punktveida heteroplazmiju) un atzīmēt tos ciānā (PHFinder metode); bultiņa atver iestatījumus un atskaiti</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Heteroplasmy: double peaks in %n column(s)</source>
        <translation>
            <numerusform>Heteroplazmija: dubultpīķi %n kolonnā</numerusform>
            <numerusform>Heteroplazmija: dubultpīķi %n kolonnās</numerusform>
            <numerusform>Heteroplazmija: dubultpīķi %n kolonnās</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Heteroplasmy Settings...</source>
        <translation>⚙ Heteroplazmijas iestatījumi...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Detection thresholds (MR, SR, AQ) and the reference region to analyse</source>
        <translation>Noteikšanas sliekšņi (MR, SR, AQ) un analizējamais atsauces apgabals</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Heteroplasmy Report...</source>
        <translation>📋 Heteroplazmijas atskaite...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Table of double peaks per read, with TSV export</source>
        <translation>Dubultpīķu tabula pa nolasījumiem, ar eksportu uz TSV</translation>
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
        <translation>✂ Apgriezt pēc kvalitātes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>⚙ Trim Settings...</source>
        <translation>⚙ Apgriešanas iestatījumi...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How «Trim Low Quality» trims read ends; trimming of reads when loading</source>
        <translation>Kā «Apgriezt pēc kvalitātes» apgriež nolasījumu galus; nolasījumu apgriešana ielādējot</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Vector Primers</source>
        <translation>✂ Apgriezt praimerus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends</source>
        <translation>Apgriezt no nolasījumu galiem praimerus, kas rādīti praimeru bibliotēkā (M13, T7, SP6, pGEX…)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍+ Bases</source>
        <translation>🔍+ Platums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase nucleotide base width spacing</source>
        <translation>Palielināt bāzu platumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍- Bases</source>
        <translation>🔍- Platums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease nucleotide base width spacing</source>
        <translation>Samazināt bāzu platumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📈+ Peaks</source>
        <translation>📈+ Pīķi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase chromatogram peak height amplitude</source>
        <translation>Palielināt hromatogrammu pīķu augstumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📉- Peaks</source>
        <translation>📉- Pīķi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease chromatogram peak height amplitude</source>
        <translation>Samazināt hromatogrammu pīķu augstumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕+ Row Height</source>
        <translation>↕+ Rindas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase the vertical row height of each track</source>
        <translation>Palielināt katra celiņa rindas augstumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕- Row Height</source>
        <translation>↕- Rindas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease the vertical row height of each track</source>
        <translation>Samazināt katra celiņa rindas augstumu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔄 Reset Zoom</source>
        <translation>🔄 Atiestatīt mērogu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset peak height, row height, and horizontal spacing to defaults</source>
        <translation>Atiestatīt pīķu augstumu, rindu augstumu un bāzu platumu uz noklusējumu</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔤 Bases Only</source>
        <translation>🔤 Tikai bāzes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide the chromatograms and show only the base letters; press again to show them</source>
        <translation>Paslēpt hromatogrammas un rādīt tikai bāzu burtus; nospiediet vēlreiz, lai tās parādītu</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>🏷 Features</source>
        <translation>🏷 Anotācijas</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+1531"/>
        <source>📋 Differences</source>
        <translation>📋 Atšķirības</translation>
    </message>
    <message>
        <location line="-1529"/>
        <source>📋 Export Differences TSV...</source>
        <translation>📋 Eksportēt atšķirības (TSV)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+318"/>
        <location line="+1209"/>
        <source>🎯 Primers</source>
        <translation>🎯 Praimeri</translation>
    </message>
    <message>
        <location line="-1524"/>
        <source>Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)</source>
        <translation>Rādīt vai slēpt bibliotēkas praimeru piesaistes vietas (atsaucē vai, ja tās nav, konsensā)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎯 Primers Tab</source>
        <translation>🎯 Cilne «Praimeri»</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📥 Import Primers FASTA...</source>
        <translation>📥 Importēt praimerus (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm apstākļi...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Salt and primer concentrations for the nearest-neighbor Tm</source>
        <translation>Sāls un praimera koncentrācijas Tm aprēķinam pēc tuvākajiem kaimiņiem</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Veidot praimerus...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design PCR or sequencing primers for the selection, or check library primers, with Primer3 (a separate program: Alignment → External Tools)</source>
        <translation>Veidot PCR vai sekvencēšanas praimerus atlasei vai pārbaudīt bibliotēkas praimerus ar Primer3 (atsevišķa programma: Izlīdzināšana → Ārējās programmas)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Sequencing Primers for Weak Regions...</source>
        <translation>🛠 Praimeri vājiem apgabaliem...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design sequencing primers (Primer3) to cover the consensus regions read by fewer than 2 reads or with a mean quality below Q20</source>
        <translation>Veidot sekvencēšanas praimerus (Primer3), kas sedz konsensa apgabalus, ko nolasījuši mazāk nekā 2 nolasījumi vai ar vidējo kvalitāti zem Q20</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧮 Calculators</source>
        <translation>🧮 Kalkulatori</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600 (the selected sequence is filled in)</source>
        <translation>Laboratorijas kalkulatori: nukleīnskābes daudzums un kopijas, ligēšana, salikšana, absorbcija, atšķaidīšana un molaritāte, OD600 (tiek ievietota atlasītā sekvence)</translation>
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
        <translation>Rādīt vai slēpt atsauces un konsensa ORF bultiņas (burtu rindas ORF A un ORF B paliek)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>➡ ORF Arrows (Ref)</source>
        <translation>➡ ORF bultiņas (ats.)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>➡ ORF Arrows (Cons)</source>
        <translation>➡ ORF bultiņas (kons.)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+1498"/>
        <source>🌳 Tree</source>
        <translation>🌳 Koks</translation>
    </message>
    <message>
        <location line="-1497"/>
        <source>Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel</source>
        <translation>Kontiga nolasījumu filoģenētiskais koks (Neighbor-Joining vai UPGMA) analīzes panelī</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>➡ ORFs Tab</source>
        <translation>➡ Cilne «ORF»</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Min ORF Length...</source>
        <translation>Min. ORF garums...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Minimum ORF Length</source>
        <translation>Minimālais ORF garums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shortest ORF to list and draw (amino acids):</source>
        <translation>Īsākais ORF, ko rādīt sarakstā un zīmēt (aminoskābes):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF A (Ref)</source>
        <translation>ORF A (ats.)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF B (Cons)</source>
        <translation>ORF B (kons.)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✂ Restriction Sites</source>
        <translation>✂ Restrikcijas vietas</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>⚙ Select Enzymes...</source>
        <translation>⚙ Izvēlēties enzīmus...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose which restriction enzymes to show or hide</source>
        <translation>Izvēlēties, kurus restrikcijas enzīmus rādīt vai slēpt</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>IUPAC Ambiguity</source>
        <translation>IUPAC kodi</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Quality-weighted</source>
        <translation>Ar kvalitātes svaru</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read bases vote with their Phred quality; close calls become N (like CAP3)</source>
        <translation>Nolasījumu bāzes balso ar savu Phred kvalitāti; tuvi gadījumi kļūst par N (kā CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Majority</source>
        <translation>Vairākums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Each read base is one vote</source>
        <translation>Katra nolasījuma bāze ir viena balss</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🔄 Auto RC</source>
        <translation>🔄 Auto-RC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically orient complementary reads to match reference strand</source>
        <translation>Automātiski orientēt komplementāros nolasījumus pēc atsauces ķēdes</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>✖ Remove Reference (Auto Contig)</source>
        <translation>✖ Noņemt atsauci (automātisks kontigs)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✖ Remove Reference</source>
        <translation>✖ Noņemt atsauci</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧩 Split into Contigs</source>
        <translation>🧩 Sadalīt kontigos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧩 Split</source>
        <translation>🧩 Sadalīt</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧰 External Tools...</source>
        <translation>🧰 Ārējās programmas...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧰 External Tools</source>
        <comment>toolbar: shorter if needed</comment>
        <translation>🧰 Ārējās programmas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bowtie 2, minimap2 and Primer3: status, location and how to install them</source>
        <translation>Bowtie 2, minimap2 un Primer3: stāvoklis, atrašanās vieta un instalēšana</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>🌐 BLASTn</source>
        <translation>🌐 BLASTn</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send selected region to NCBI BLASTn in web browser</source>
        <translation>Sūtīt atlasīto apgabalu uz NCBI BLASTn tīmekļa pārlūkā</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📊 Properties</source>
        <translation>📊 Īpašības</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity</source>
        <translation>Rādīt GC profilu, aptuveno Tm, molekulmasu un Kaita–Dulitla hidrofobitāti</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔊 Read Aloud</source>
        <translation>🔊 Lasīt skaļi</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔇 Stop</source>
        <translation>🔇 Apturēt</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project As...</source>
        <translation>💾 Saglabāt projektu kā...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Virtuālais gēls...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Simulate an agarose gel of the consensus digested with the selected restriction enzymes</source>
        <translation>Modelēt konsensa agarozes gēlu pēc šķelšanas ar izvēlētajiem restrikcijas enzīmiem</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⌨ Command-line options...</source>
        <translation>⌨ Komandrindas parametri...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ℹ About ChromaZ...</source>
        <translation>ℹ Par ChromaZ...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Qt...</source>
        <translation>Par Qt...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;File</source>
        <translation>&amp;Fails</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🕘 Open Recent</source>
        <translation>🕘 Nesenie</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+220"/>
        <source>📤 Export</source>
        <translation>📤 Eksports</translation>
    </message>
    <message>
        <location line="-201"/>
        <source>&amp;Edit</source>
        <translation>&amp;Rediģēt</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>🔧 Search Options</source>
        <translation>🔧 Meklēšanas opcijas</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;View</source>
        <translation>&amp;Skats</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>☰ Header Rows</source>
        <translation>☰ Galvenes rindas</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;Alignment</source>
        <translation>&amp;Izlīdzināšana</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧬 Algorithm</source>
        <translation>🧬 Algoritms</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚙ minimap2 Preset</source>
        <translation>⚙ minimap2 iestatījums</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚖ Consensus</source>
        <translation>⚖ Konsenss</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Analysis</source>
        <translation>&amp;Analīze</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>&amp;Speech</source>
        <translation>R&amp;una</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎙 Select Voice</source>
        <translation>🎙 Izvēlēties balsi</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⏱ Speed Presets</source>
        <translation>⏱ Runas ātrums</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (ļoti lēni)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (lēni)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (parasti)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (ātri)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (ātrāk)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (ļoti ātri)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (divreiz ātrāk)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&amp;Help</source>
        <translation>&amp;Palīdzība</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>🌐 Language</source>
        <translation>🌐 Valoda</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System default (%1)</source>
        <translation>Kā sistēmā (%1)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language</source>
        <translation>Valoda</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The new language of the interface is used after ChromaZ is restarted.</source>
        <translation>Jaunā saskarnes valoda tiks izmantota pēc ChromaZ restartēšanas.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>File &amp; Project</source>
        <translation>Fails un projekts</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Export the consensus, the alignment, the reads, traces, images and tables</source>
        <translation>Eksportēt konsensu, izlīdzinājumu, nolasījumus, hromatogrammas, attēlus un tabulas</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language of the interface (the new language is used after a restart)</source>
        <translation>Saskarnes valoda (jaunā valoda darbosies pēc restartēšanas)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment &amp; Assembly</source>
        <translation>Izlīdzināšana un salikšana</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Algo: </source>
        <translation> Algoritms: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select pairwise alignment algorithm</source>
        <translation>Izvēlēties pāru izlīdzināšanas algoritmu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Preset: </source>
        <translation> Iestatījums: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads</source>
        <translation>minimap2 iestatījums (-x): map-ont der gan Sangera, gan Nanopore nolasījumiem</translation>
    </message>
    <message>
        <location line="+17"/>
        <source> Min Id%: </source>
        <translation> Min. Id%: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum identity threshold to include read into contig</source>
        <translation>Minimālā identitāte, lai nolasījumu iekļautu kontigā</translation>
    </message>
    <message>
        <location line="+16"/>
        <source> Code: </source>
        <translation> Kods: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Genetic Code Translation Table</source>
        <translation>Ģenētiskā koda tabula translācijai</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Standard</source>
        <translation>Standarta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vertebrate Mito</source>
        <translation>Mugurkaulnieku mito.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bacterial/Plastid</source>
        <translation>Baktēriju/plastīdu</translation>
    </message>
    <message>
        <location line="+9"/>
        <source> Refine: </source>
        <translation> Kārtas: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)</source>
        <translation>Konsensa precizēšanas kārtas: no jauna izlīdzināt visus nolasījumus pret iepriekšējās kārtas konsensu (0 — izslēgts)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source> Threads: </source>
        <translation> Pavedieni: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Worker threads for read alignment (auto = number of CPU cores)</source>
        <translation>Pavedieni nolasījumu izlīdzināšanai (auto — pēc procesora kodolu skaita)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>View &amp; Zoom</source>
        <translation>Skats un mērogs</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Edit &amp; Navigation</source>
        <translation>Rediģēšana un navigācija</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+807"/>
        <source>Find bases...</source>
        <translation>Meklēt bāzes...</translation>
    </message>
    <message>
        <location line="-796"/>
        <source>Search options: IUPAC codes, mismatches, protein</source>
        <translation>Meklēšanas opcijas: IUPAC kodi, nesakritības, proteīns</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Analysis &amp; Tools</source>
        <translation>Analīze un rīki</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Results &amp; Annotations</source>
        <translation>Rezultāti un anotācijas</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Text-to-Speech Controls</source>
        <translation>Lasīšana skaļi</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Load Reference Sequence</source>
        <translation>Ielādēt atsauces sekvenci</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Text (*.txt);;All Files (*)</source>
        <translation>Sekvenču faili (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Teksts (*.txt);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+5"/>
        <source>Load Reference</source>
        <translation>Ielādēt atsauci</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not extract a valid sequence from the selected file.</source>
        <translation>No atlasītā faila neizdevās iegūt derīgu sekvenci.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not read the reference file:
</source>
        <translation>Atsauces failu neizdevās nolasīt:
</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The reference is %1 bp long; ChromaZ supports references up to %2 bp.</source>
        <translation>Atsauces garums ir %1 bp; ChromaZ atbalsta atsauces līdz %2 bp.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Reference loaded: %1 (%2 bp%3%4%5)</source>
        <translation>Atsauce ielādēta: %1 (%2 bp%3%4%5)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, circular</source>
        <translation>, cirkulāra</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, %1 features</source>
        <translation>, %1 anotācijas</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>, %n primer(s) added to the library</source>
        <translation>
            <numerusform>, %n praimeris pievienots bibliotēkai</numerusform>
            <numerusform>, %n praimeri pievienoti bibliotēkai</numerusform>
            <numerusform>, %n praimeru pievienots bibliotēkai</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear Workspace</source>
        <translation>Notīrīt darba vietu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Are you sure you want to remove all loaded tracks and reset the alignment view?</source>
        <translation>Vai tiešām noņemt visus ielādētos celiņus un atiestatīt izlīdzinājuma skatu?</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>About ChromaZ</source>
        <translation>Par ChromaZ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger Chromatogram Alignment &amp; Contig Editor&lt;/b&gt;&lt;/p&gt;&lt;p&gt;High-performance cross-platform application for Sanger trace inspection, contig assembly, restriction mapping, and sequence analysis.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Author:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Released under the MIT License.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Built with &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, see Help → About Qt).&lt;/p&gt;&lt;p&gt;Restriction enzyme data: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, a free and independent resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs that ChromaZ only runs; they are not part of ChromaZ.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sangera hromatogrammu izlīdzināšana un kontigu redaktors&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Ātra starpplatformu lietotne Sangera hromatogrammu pārbaudei, kontigu salikšanai, restrikcijas kartēšanai un sekvenču analīzei.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Autors:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Izplatīts ar MIT licenci.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Veidots ar &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, sk. Palīdzība → Par Qt).&lt;/p&gt;&lt;p&gt;Restrikcijas enzīmu dati: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt; — brīvs un neatkarīgs resurss; par REBASE datiem maksa netiek iekasēta (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Punktveida heteroplazmija: PHFinder metode (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) un Primer3 (GPL-2.0-or-later) ir atsevišķas programmas, ko ChromaZ tikai palaiž; tās nav ChromaZ daļa.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Third-Party Licenses...</source>
        <translation>Trešo pušu licences...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The third-party notices could not be read.</source>
        <translation>Trešo pušu paziņojumus neizdevās nolasīt.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Third-Party Licenses</source>
        <translation>Trešo pušu licences</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open Sequencing / Alignment Files</source>
        <translation>Atvērt sekvencēšanas / izlīdzināšanas failus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)</source>
        <translation>Visi atbalstītie faili (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Teksts (*.txt);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>%1 (unsupported format)</source>
        <translation>%1 (neatbalstīts formāts)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Files</source>
        <translation>Atvērt failus</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not load:
%1</source>
        <translation>Neizdevās ielādēt:
%1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Project</source>
        <translation>Atvērt projektu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:
%1</source>
        <translation>Projektu neizdevās ielādēt. Fails var būt nelasāms, bojāts vai nav ChromaZ projekts:
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open ChromaZ Project</source>
        <translation>Atvērt ChromaZ projektu</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+24"/>
        <source>ChromaZ Project (*.ChromaZ)</source>
        <translation>ChromaZ projekts (*.ChromaZ)</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Save Project</source>
        <translation>Saglabāt projektu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be saved to:
%1

%2</source>
        <translation>Projektu neizdevās saglabāt:
%1

%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save ChromaZ Project</source>
        <translation>Saglabāt ChromaZ projektu</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsaved changes</source>
        <translation>Nesaglabātas izmaiņas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The workspace has unsaved changes. Save the project before continuing?</source>
        <translation>Darba vietā ir nesaglabātas izmaiņas. Saglabāt projektu pirms turpināšanas?</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Clear list</source>
        <translation>Notīrīt sarakstu</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Recent</source>
        <translation>Nesenie</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file no longer exists:
%1</source>
        <translation>Fails vairs neeksistē:
%1</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+40"/>
        <location line="+3"/>
        <source>Restore session</source>
        <translation>Atjaunot sesiju</translation>
    </message>
    <message>
        <location line="-41"/>
        <source>An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).
Restore it?</source>
        <translation>Atrasta automātiski saglabāta sesija no %1 (iespējams, ChromaZ tika negaidīti aizvērta).
Atjaunot to?</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).
Restore them?</source>
        <translation>
            <numerusform>Atrasta automātiski saglabāta %n loga sesija no %1 (ChromaZ, iespējams, tika aizvērta negaidīti).
Atjaunot?</numerusform>
            <numerusform>Atrastas automātiski saglabātas %n logu sesijas no %1 (ChromaZ, iespējams, tika aizvērta negaidīti).
Atjaunot?</numerusform>
            <numerusform>Atrastas automātiski saglabātas %n logu sesijas no %1 (ChromaZ, iespējams, tika aizvērta negaidīti).
Atjaunot?</numerusform>
        </translation>
    </message>
    <message>
        <location line="+38"/>
        <source>The autosaved session could not be loaded. The file was kept as:
%1</source>
        <translation>Automātiski saglabāto sesiju neizdevās ielādēt. Fails saglabāts kā:
%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The autosaved session could not be loaded. The file was left in place:
%1</source>
        <translation>Automātiski saglabāto sesiju neizdevās ielādēt. Fails atstāts savā vietā:
%1</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>Move the %n read(s) below the red line into new windows: they are assembled into contigs (Min Id%), one window per contig; reads that join no contig go to one more window</source>
        <translation>
            <numerusform>Pārvietot %n lasījumu zem sarkanās līnijas uz jauniem logiem: lasījumi tiek salikti kontigos (Min Id%), katrs kontigs savā logā; lasījumi, kas neiekļūst nevienā kontigā, — vēl vienā logā</numerusform>
            <numerusform>Pārvietot %n lasījumus zem sarkanās līnijas uz jauniem logiem: tie tiek salikti kontigos (Min Id%), katrs kontigs savā logā; lasījumi, kas neiekļūst nevienā kontigā, — vēl vienā logā</numerusform>
            <numerusform>Pārvietot %n lasījumus zem sarkanās līnijas uz jauniem logiem: tie tiek salikti kontigos (Min Id%), katrs kontigs savā logā; lasījumi, kas neiekļūst nevienā kontigā, — vēl vienā logā</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+35"/>
        <source>All reads are in the contig: nothing to split</source>
        <translation>Visi lasījumi ir kontigā: nav ko sadalīt</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Wait until the alignment is finished</source>
        <translation>Uzgaidiet, līdz izlīdzināšana beigsies</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Assembling contigs from the reads below the line…</source>
        <translation>Kontigu salikšana no lasījumiem zem līnijas…</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+26"/>
        <source>Split into Contigs</source>
        <translation>Sadalīt kontigos</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Splitting cancelled</source>
        <translation>Sadalīšana atcelta</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The reads below the line form no contig at Min Id% = %1%</source>
        <translation>Lasījumi zem līnijas neveido nevienu kontigu pie Min Id% = %1%</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Contig %1</source>
        <translation>Kontigs %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unassembled reads</source>
        <translation>Nesalikti lasījumi</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n read(s) form no contig: moved to a new window</source>
        <translation>
            <numerusform>%n lasījums neveido kontigu: pārvietots uz jaunu logu</numerusform>
            <numerusform>%n lasījumi neveido kontigu: pārvietoti uz jaunu logu</numerusform>
            <numerusform>%n lasījumu neveido kontigu: pārvietoti uz jaunu logu</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n new contig window(s)</source>
        <translation>
            <numerusform>%n jauns kontiga logs</numerusform>
            <numerusform>%n jauni kontigu logi</numerusform>
            <numerusform>%n jaunu kontigu logu</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n read(s) joined no contig</source>
        <translation>
            <numerusform>; %n lasījums neiekļuva nevienā kontigā</numerusform>
            <numerusform>; %n lasījumi neiekļuva nevienā kontigā</numerusform>
            <numerusform>; %n lasījumu neiekļuva nevienā kontigā</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Show or hide the annotations (features) of the reference</source>
        <translation>Rādīt vai slēpt atsauces anotācijas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features</source>
        <translation>Atsaucei nav anotāciju: ielādējiet GenBank atsauci (.gb, .gbk), lai redzētu tās anotācijas</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Differences of the consensus from the reference (the arrow exports them as TSV)</source>
        <translation>Konsensa atšķirības no atsauces (bultiņa tās eksportē kā TSV)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to see differences</source>
        <translation>Ielādējiet atsauces sekvenci, lai redzētu atšķirības</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+264"/>
        <source>No alignment</source>
        <translation>Nav izlīdzinājuma</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q&lt;20): %7</source>
        <translation>Kolonnas: %1   |   Pārklātas: %2 (%3%)   |   Vid. dziļums: %4   |   Maks. dziļums: %5   |   Dziļums ≥ 2: %6%   |   Kolonnas Q&lt;20: %7</translation>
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
        <translation>Praimeri vājiem apgabaliem</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>There is no consensus yet: open and align reads first.</source>
        <translation>Konsensa vēl nav: vispirms atveriet un izlīdziniet nolasījumus.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Every consensus base is read by at least 2 reads with a mean quality of Q20 or more.</source>
        <translation>Katru konsensa bāzi ir nolasījuši vismaz 2 nolasījumi ar vidējo kvalitāti Q20 vai augstāku.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>%n weak region(s) (%1 bp): press «Design» for sequencing primers</source>
        <translation>
            <numerusform>%n vājš apgabals (%1 bp): nospiediet «Veidot», lai iegūtu sekvencēšanas praimerus</numerusform>
            <numerusform>%n vāji apgabali (%1 bp): nospiediet «Veidot», lai iegūtu sekvencēšanas praimerus</numerusform>
            <numerusform>%n vāju apgabalu (%1 bp): nospiediet «Veidot», lai iegūtu sekvencēšanas praimerus</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tm Conditions</source>
        <translation>Tm apstākļi</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties».</source>
        <translation>Bibliotēkas praimeru un atlases Tm pēc tuvākajiem kaimiņiem (SantaLucia 1998) logā «Īpašības».</translation>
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
        <translation>Praimeris:</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Find protein...</source>
        <translation>Meklēt proteīnu...</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+16"/>
        <source>Go to</source>
        <translation>Pāriet uz</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>position in the reference, c1234 or a feature name</source>
        <translation>pozīcija atsaucē, c1234 vai anotācijas nosaukums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>position in the consensus or c1234 (column)</source>
        <translation>pozīcija konsensā vai c1234 (kolonna)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Go to:</source>
        <translation>Pāriet uz:</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+1"/>
        <location line="+4"/>
        <location line="+1"/>
        <source>Export Aligned Reads</source>
        <translation>Eksportēt izlīdzinātos nolasījumus</translation>
    </message>
    <message>
        <location line="-6"/>
        <location line="+11"/>
        <location line="+23"/>
        <source>There are no reads to export.</source>
        <translation>Nav nolasījumu, ko eksportēt.</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Include the %1 reads excluded from the contig?</source>
        <translation>Iekļaut %1 no kontiga izslēgtos nolasījumus?</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>The file could not be written:
</source>
        <translation>Failu neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Aligned reads written: </source>
        <translation>Izlīdzinātie nolasījumi ierakstīti: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <location line="+3"/>
        <location line="+5"/>
        <source>Export Reads</source>
        <translation>Eksportēt nolasījumus</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>As aligned (reverse reads reverse-complemented)</source>
        <translation>Kā izlīdzināti (pretējie nolasījumi — reversajā komplementā)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Original (as read)</source>
        <translation>Sākotnējie (kā nolasīti)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orientation of the reads:</source>
        <translation>Nolasījumu orientācija:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reads written: </source>
        <translation>Nolasījumi ierakstīti: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <source>Export Consensus FASTQ</source>
        <translation>Eksportēt konsensu FASTQ</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+6"/>
        <source>Export Edited Trace</source>
        <translation>Eksportēt rediģēto hromatogrammu</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Export Edited Trace (SCF)</source>
        <translation>Eksportēt rediģēto hromatogrammu (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The read has no trace data, or the file could not be written:
</source>
        <translation>Nolasījumam nav hromatogrammas datu vai failu neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Folder for the edited traces of all reads (SCF)</source>
        <translation>Mape visu nolasījumu rediģētajām hromatogrammām (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 of %2 reads written as SCF to %3</source>
        <translation>%1 no %2 nolasījumiem ierakstīti kā SCF mapē %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, kļūdu robeža %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>bases below Phred %1</source>
        <translation>bāzes zem Phred %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>; reads that would become shorter than %1 bases stay whole</source>
        <translation>; nolasījumi, kas kļūtu īsāki par %1 bāzēm, paliek veseli</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the low-quality ends of all reads now (%1).
The arrow opens Trim Settings.</source>
        <translation>Apgriezt visu nolasījumu zemas kvalitātes galus tagad (%1).
Bultiņa atver apgriešanas iestatījumus.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>⚖ Consensus: Majority</source>
        <translation>⚖ Pēc vairākuma</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>⚖ Consensus: Quality</source>
        <translation>⚖ Pēc kvalitātes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: each read base is one vote (click to change)</source>
        <translation>Konsenss: katra nolasījuma bāze ir viena balss (noklikšķiniet, lai mainītu)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: read bases vote with their Phred quality (click to change)</source>
        <translation>Konsenss: nolasījumu bāzes balso ar savu Phred kvalitāti (noklikšķiniet, lai mainītu)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Analysis Panel</source>
        <translation>Analīzes panelis</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🗺 Coverage</source>
        <translation>🗺 Pārklājums</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🛠 Design...</source>
        <translation>🛠 Veidot...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check with Primer3</source>
        <translation>🔍 Pārbaudīt ar Primer3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tm, GC, self-dimers, hairpin and 3&apos; end stability by Primer3 for the primers selected in this table (all primers when no row is selected); they are ticked in the «Design Primers» window</source>
        <translation>Tm, GC, pašdimēri, matadata un 3&apos; gala stabilitāte no Primer3 šajā tabulā atlasītajiem praimeriem (visiem, ja neviena rinda nav atlasīta); logā «Praimeru veidošana» tie tiek atzīmēti</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>🔖 Bookmarks</source>
        <translation>🔖 Grāmatzīmes</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>🗂 Analysis Panel</source>
        <translation>🗂 Analīzes panelis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show or hide the analysis panel at the bottom of the window</source>
        <translation>Rādīt vai slēpt analīzes paneli loga apakšā</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Command-line options</source>
        <translation>Komandrindas parametri</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>Aizvērt</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Find Sequence</source>
        <translation>Meklēt sekvenci</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nucleotide query string:</source>
        <translation>Meklējamā nukleotīdu sekvence:</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>minimap2 -x %1</source>
        <translation>minimap2 -x %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needs minimap2 2.%1 or later (installed: %2)</source>
        <translation>Vajadzīgs minimap2 2.%1 vai jaunāks (instalēts: %2)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Align the reads to the reference with %1 (external program)</source>
        <translation>Izlīdzināt nolasījumus pret atsauci ar %1 (ārēja programma)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to enable %1</source>
        <translation>Ielādējiet atsauces sekvenci, lai ieslēgtu %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Forget the loaded reference: build the contig from the reads again and re-align</source>
        <translation>Aizmirst ielādēto atsauci: no jauna veidot kontigu no nolasījumiem un izlīdzināt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No reference is loaded: the contig is built from the reads</source>
        <translation>Atsauce nav ielādēta: kontigs tiek veidots no nolasījumiem</translation>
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
        <translation>Liela nolasījumu kopa</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; contains %2 reads (%3 bases). Loading all of them needs about %4 of memory and makes the alignment slow.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; satur %2 nolasījumus (%3 bāzes). To visu ielādei vajag ap %4 atmiņas, un izlīdzināšana būs lēna.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reads to load:</source>
        <translation>Ielādējamie nolasījumi:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Load All</source>
        <translation>Ielādēt visus</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A random sample (always the same for the same file), in the original order</source>
        <translation>Nejauša izlase (vienam failam vienmēr tā pati), sākotnējā secībā</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The longest reads, in the original order</source>
        <translation>Garākie nolasījumi, sākotnējā secībā</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Random %1</source>
        <translation>Nejauši: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Longest %1</source>
        <translation>Garākie: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Turn on 🔵 Heteroplasmy to find double peaks</source>
        <translation>Ieslēdziet 🔵 Heteroplazmija, lai meklētu dubultpīķus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks found with the current settings</source>
        <translation>Ar pašreizējiem iestatījumiem dubultpīķi nav atrasti</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Jump to the next double peak (point heteroplasmy)</source>
        <translation>Pāriet uz nākamo dubultpīķi (punktveida heteroplazmija)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to the previous double peak (point heteroplasmy)</source>
        <translation>Pāriet uz iepriekšējo dubultpīķi (punktveida heteroplazmija)</translation>
    </message>
</context>
<context>
    <name>MiniMapWidget</name>
    <message>
        <location filename="../minimapwidget.cpp" line="+41"/>
        <source>No alignment</source>
        <translation>Nav izlīdzinājuma</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>max depth %1</source>
        <translation>maks. dziļums %1</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>n/a</source>
        <translation>n/p</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Column %1
Depth: %2
Mean Phred: %3</source>
        <translation>Kolonna %1
Dziļums: %2
Vid. Phred: %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
GC (50-bp window): %1 %</source>
        <translation>
GC (50 bp logs): %1 %</translation>
    </message>
</context>
<context>
    <name>Minimap2</name>
    <message>
        <location filename="../minimap2.cpp" line="+84"/>
        <source>lr:hq — accurate long reads (Q20+)</source>
        <translation>lr:hq — precīzi gari nolasījumi (Q20+)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sr — short reads</source>
        <translation>sr — īsi nolasījumi</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>minimap2 was not found.</source>
        <translation>minimap2 nav atrasts.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown minimap2 preset: %1</source>
        <translation>Nezināms minimap2 iestatījums: %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not create a temporary folder for minimap2: %1</source>
        <translation>Neizdevās izveidot pagaidu mapi programmai minimap2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>minimap2: aligning reads</source>
        <translation>minimap2: izlīdzina nolasījumus</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>minimap2 did not write its result (%1).</source>
        <translation>minimap2 neierakstīja rezultātu (%1).</translation>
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
        <translation>Ats.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cons</source>
        <translation>Kons.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Min length:</source>
        <translation>Min. garums:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortest ORF to list and to draw (amino acids, without the stop codon)</source>
        <translation>Īsākais ORF, ko rādīt sarakstā un zīmēt (aminoskābes, bez stopkodona)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Starts:</source>
        <translation> Starti:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ATG + alternative</source>
        <translation>ATG + alternatīvie</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop to stop</source>
        <translation>No stopa līdz stopam</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start codons: ATG; ATG and the alternative starts of the genetic code (toolbar «Code»); or any codon after a stop</source>
        <translation>Starta kodoni: ATG; ATG un ģenētiskā koda alternatīvie starti (rīkjosla «Kods»); vai jebkurš kodons pēc stopa</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Protein</source>
        <translation>Kopēt proteīnu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the protein of the selected ORF</source>
        <translation>Kopēt atlasītā ORF proteīnu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy DNA</source>
        <translation>Kopēt DNS</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the DNA of the selected ORF (5&apos;→3&apos; on its strand)</source>
        <translation>Kopēt atlasītā ORF DNS (5&apos;→3&apos; tā ķēdē)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein Properties...</source>
        <translation>Proteīna īpašības...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass, composition and hydrophobicity of the selected ORF protein</source>
        <translation>Atlasītā ORF proteīna masa, sastāvs un hidrofobitāte</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export Proteins (FASTA)...</source>
        <translation>Eksportēt proteīnus (FASTA)...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the proteins of all listed ORFs</source>
        <translation>Saglabāt visu sarakstā esošo ORF proteīnus</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sequence</source>
        <translation>Sekvence</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Frame</source>
        <translation>Rāmis</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start</source>
        <translation>Sākums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>End</source>
        <translation>Beigas</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Ķēde</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (aa)</source>
        <translation>Garums (aa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Partial</source>
        <translation>Nepilnīgs</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass (kDa)</source>
        <translation>Masa (kDa)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No stop codon before the end of the sequence</source>
        <translation>Pirms sekvences beigām nav stopkodona</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Reference</source>
        <translation>Atsauce</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Contig</source>
        <translation>Kontigs</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>Konsenss</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>partial</source>
        <translation>nepilnīgs</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>  %n ORF(s) on the reference, %1 on the consensus</source>
        <translation>
            <numerusform>  %n ORF atsaucē, %1 konsensā</numerusform>
            <numerusform>  %n ORF atsaucē, %1 konsensā</numerusform>
            <numerusform>  %n ORF atsaucē, %1 konsensā</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>  %n ORF(s) on the consensus</source>
        <translation>
            <numerusform>  %n ORF konsensā</numerusform>
            <numerusform>  %n ORF konsensā</numerusform>
            <numerusform>  %n ORF konsensā</numerusform>
        </translation>
    </message>
    <message>
        <location line="+45"/>
        <location line="+2"/>
        <source>Export ORF Proteins</source>
        <translation>Eksportēt ORF proteīnus</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>Failu neizdevās ierakstīt:
%1</translation>
    </message>
</context>
<context>
    <name>PhReportDialog</name>
    <message>
        <location filename="../heteroplasmydialogs.cpp" line="+27"/>
        <source>Double peak</source>
        <translation>Dubultpīķis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks</source>
        <translation>Nav dubultpīķu</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skipped: mean quality %1 &lt; %2</source>
        <translation>Izlaists: vidējā kvalitāte %1 &lt; %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: no chromatogram</source>
        <translation>Izlaists: nav hromatogrammas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: the read does not cover the region</source>
        <translation>Izlaists: nolasījums nesedz apgabalu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not aligned yet</source>
        <translation>Izlaists: vēl nav izlīdzināts</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not in the contig</source>
        <translation>Izlaists: nav kontigā</translation>
    </message>
    <message>
        <location line="+116"/>
        <source>Point Heteroplasmy Report</source>
        <translation>Punktveida heteroplazmijas atskaite</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track</source>
        <translation>Celiņš</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Ķēde</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref pos</source>
        <translation>Ats. poz.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Column</source>
        <translation>Kolonna</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Read base</source>
        <translation>Poz. nolasījumā</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Called</source>
        <translation>Nolasīts</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main</source>
        <translation>Galvenais</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary</source>
        <translation>Sekundārais</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ratio %</source>
        <translation>Attiecība %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main height</source>
        <translation>Galvenā augstums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary height</source>
        <translation>Sekundārā augstums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Vid. Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>Stāvoklis</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Double-click a double peak to show it in the alignment</source>
        <translation>Dubultklikšķis uz dubultpīķa parāda to izlīdzinājumā</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>💾 Export TSV...</source>
        <translation>💾 Eksportēt TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Aizvērt</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n double peak(s)</source>
        <translation>
            <numerusform>%n dubultpīķis</numerusform>
            <numerusform>%n dubultpīķi</numerusform>
            <numerusform>%n dubultpīķu</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source> in %1 of %n analysed read(s)</source>
        <translation>
            <numerusform> %1 no %n analizētā nolasījuma</numerusform>
            <numerusform> %1 no %n analizētajiem nolasījumiem</numerusform>
            <numerusform> %1 no %n analizētajiem nolasījumiem</numerusform>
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
        <translation>, apgabals %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region from %1</source>
        <translation>, apgabals no %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region up to %1</source>
        <translation>, apgabals līdz %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Highlighting in the alignment is off (🔵 Heteroplasmy).</source>
        <translation> Izcelšana izlīdzinājumā ir izslēgta (🔵 Heteroplazmija).</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+6"/>
        <source>Export Heteroplasmy Report</source>
        <translation>Eksportēt heteroplazmijas atskaiti</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Tab-separated values (*.tsv);;All files (*)</source>
        <translation>Ar tabulāciju atdalītas vērtības (*.tsv);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not write %1: %2</source>
        <translation>Neizdevās ierakstīt %1: %2</translation>
    </message>
</context>
<context>
    <name>PhSettingsDialog</name>
    <message>
        <location line="-185"/>
        <source>Point Heteroplasmy Settings</source>
        <translation>Punktveida heteroplazmijas iestatījumi</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find and highlight double peaks (point heteroplasmy)</source>
        <translation>Atrast un izcelt dubultpīķus (punktveida heteroplazmiju)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>MR: a base is reported when its secondary peak is at least this percentage of the main peak.</source>
        <translation>MR: bāzi uzrāda, ja tās sekundārais pīķis ir vismaz šis procents no galvenā pīķa.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Main ratio (MR):</source>
        <translation>Galvenā attiecība (MR):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off.</source>
        <translation>SR: trīs kaimiņbāzu sekundārie pīķi katrā pusē nedrīkst pārsniegt SR × sekundāro pīķi, lai īsts dubultpīķis izceltos uz fona trokšņa. 100 izslēdz šo filtru.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Secondary ratio (SR):</source>
        <translation>Sekundārā attiecība (SR):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AQ: reads whose mean Phred quality in the analysed region is lower are skipped (reads without quality values are always analysed). 0 turns this filter off.</source>
        <translation>AQ: nolasījumi, kuru vidējā Phred kvalitāte analizētajā apgabalā ir zemāka, tiek izlaisti (nolasījumi bez kvalitātes vērtībām tiek analizēti vienmēr). 0 izslēdz šo filtru.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum mean quality (AQ):</source>
        <translation>Minimālā vidējā kvalitāte (AQ):</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>start of each read</source>
        <translation>katra nolasījuma sākums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>First reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Pirmā analizējamā atsauces pozīcija (no 1, robus neskaitot); 0 — bez ierobežojuma.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region from:</source>
        <translation>Apgabals no:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>end of each read</source>
        <translation>katra nolasījuma beigas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Last reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Pēdējā analizējamā atsauces pozīcija (no 1, robus neskaitot); 0 — bez ierobežojuma.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region to:</source>
        <translation>Apgabals līdz:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.</source>
        <translation>Metode: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Noklusējums MR 20 %, SR 0.4, AQ 40. Apgabals tiek saglabāts tikai šai sesijai.</translation>
    </message>
</context>
<context>
    <name>Primer3</name>
    <message>
        <location filename="../primer3.cpp" line="+302"/>
        <source>Primer3 (primer3_core and its primer3_config folder) was not found.</source>
        <translation>Primer3 (primer3_core un tā mape primer3_config) nav atrasts.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Primer3 could not be started (%1): %2</source>
        <translation>Primer3 neizdevās palaist (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Primer3 did not finish within %1 s.</source>
        <translation>Primer3 nepabeidza darbu %1 s laikā.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Primer3 stopped unexpectedly</source>
        <translation>Primer3 negaidīti apstājās</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 failed (exit code %1)</source>
        <translation>Primer3 kļūda (izejas kods %1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 returned %1 of %2 results</source>
        <translation>Primer3 atgrieza %1 no %2 rezultātiem</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>the primer has no sequence</source>
        <translation>praimerim nav sekvences</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 checks primers of up to %1 nt</source>
        <translation>Primer3 pārbauda praimerus līdz %1 nt</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)</source>
        <translation>Primer3 pārbauda tikai praimerus no A, C, G, T un N (bez citiem IUPAC kodiem)</translation>
    </message>
</context>
<context>
    <name>PrimerDesignDialog</name>
    <message>
        <location filename="../primerdesigndialog.cpp" line="+51"/>
        <source>Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ&apos;s Tm of the same primer.</source>
        <translation>Aprēķinājis Primer3 (SantaLucia 1998, kā ChromaZ) ar sāls un praimera koncentrācijām no «Tm apstākļi»; Primer3 ņem vērā arī 0.6 mM dNTP, kas saista Mg²⁺, tāpēc tā Tm parasti ir par 1–2 °C zemāka nekā tā paša praimera Tm ChromaZ.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; well below the annealing temperature is safe.</source>
        <translation>Paredzētās struktūras kušanas temperatūra (Primer3 *_TH vērtības): jo zemāka, jo labāk; krietni zem atkvēlināšanas temperatūras ir droši.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Design Primers (Primer3)</source>
        <translation>Praimeru veidošana (Primer3)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The consensus (bases below Q20 are avoided) or the loaded reference, without gaps</source>
        <translation>Konsenss (bāzes zem Q20 tiek apietas) vai ielādētā atsauce, bez robiem</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Template:</source>
        <translation>Matrica:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PCR primers around the target</source>
        <translation>PCR praimeri ap mērķi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequencing primers to cover the target</source>
        <translation>Sekvencēšanas praimeri mērķa pārklāšanai</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check library primers</source>
        <translation>Pārbaudīt bibliotēkas praimerus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Task:</source>
        <translation>Uzdevums:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>e.g. 120-480; several for sequencing: 1-120, 860-1230</source>
        <translation>piem., 120-480; sekvencēšanai var vairākus: 1-120, 860-1230</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Positions in the template without gaps, from 1</source>
        <translation>Pozīcijas matricā bez robiem, no 1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Selection</source>
        <translation>Izmantot atlasi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take the target from the selection in the alignment</source>
        <translation>Ņemt mērķi no atlases izlīdzinājumā</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Target:</source>
        <translation>Mērķis:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>auto: the target length + 40</source>
        <translation>auto: mērķa garums + 40</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>auto: the target length + 400</source>
        <translation>auto: mērķa garums + 400</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>to</source>
        <translation>līdz</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Product size:</source>
        <translation>Produkta izmērs:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pairs to return:</source>
        <translation>Atgriežamie pāri:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases after a primer are not counted</source>
        <translation>Attālums starp praimeriem vienā ķēdē (PRIMER_SEQUENCING_SPACING); pirmās 50 bāzes pēc praimera netiek skaitītas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Usable read length:</source>
        <translation>Izmantojamais nolasījuma garums:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tick All</source>
        <translation>Atzīmēt visus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Untick All</source>
        <translation>Noņemt visas atzīmes</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+19"/>
        <source>min</source>
        <translation>min.</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+19"/>
        <source>opt</source>
        <translation>opt.</translation>
    </message>
    <message>
        <location line="-18"/>
        <location line="+19"/>
        <source>max</source>
        <translation>maks.</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Primer length (nt):</source>
        <translation>Praimera garums (nt):</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Primer Tm:</source>
        <translation>Praimera Tm:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm apstākļi...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Atcelt</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Select rows to see the primers as dashed arrows in the «Primer sites» row</source>
        <translation>Atlasiet rindas, lai redzētu praimerus kā svītrotas bultiņas praimeru vietu rindā</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Add to Library</source>
        <translation>🎯 Pievienot bibliotēkai</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the selected primers (all, when no row is selected) to the primer library as «&lt;name&gt;_F1», «&lt;name&gt;_R1», …</source>
        <translation>Pievienot atlasītos praimerus (ja neviena rinda nav atlasīta — visus) praimeru bibliotēkai kā «&lt;nosaukums&gt;_F1», «&lt;nosaukums&gt;_R1», …</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Table</source>
        <translation>📋 Kopēt tabulu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Aizvērt</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Select a region in the alignment first.</source>
        <translation>Vispirms atlasiet apgabalu izlīdzinājumā.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancelling…</source>
        <translation>Atceļ…</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Consensus (%1 bp)</source>
        <translation>Konsenss (%1 bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reference (%1 bp)</source>
        <translation>Atsauce (%1 bp)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>🔍 Check</source>
        <translation>🔍 Pārbaudīt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🛠 Design</source>
        <translation>🛠 Veidot</translation>
    </message>
    <message numerus="yes">
        <location line="+394"/>
        <source>%n of %1 primer(s) ticked: press «Check Ticked».</source>
        <translation>
            <numerusform>Atzīmēts %n no %1 praimeriem: nospiediet «Pārbaudīt atzīmētos».</numerusform>
            <numerusform>Atzīmēti %n no %1 praimeriem: nospiediet «Pārbaudīt atzīmētos».</numerusform>
            <numerusform>Atzīmēti %n no %1 praimeriem: nospiediet «Pārbaudīt atzīmētos».</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Vietas: uz atsauces, + tiešā un − pretējā virkne, pozīcijas no 1 (līdz 2 nesakritībām, pēdējās 8 bāzes precīzi).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Vietas: uz konsensa, + tiešā un − pretējā virkne, pozīcijas no 1 (līdz 2 nesakritībām, pēdējās 8 bāzes precīzi).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No template: binding sites are not searched.</source>
        <translation>Nav matricas: saistīšanās vietas netiek meklētas.</translation>
    </message>
    <message>
        <location line="-330"/>
        <source>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures are calculated by Primer3.</source>
        <translation>Na⁺ %1 mM, Mg²⁺ %2 mM, praimeris %3 nM — no «Tm apstākļi»; Tm un sekundārās struktūras aprēķina Primer3.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Cannot read the target «%1»: use ranges like 120-480.</source>
        <translation>Neizdevās nolasīt mērķi «%1»: izmantojiet diapazonus, piemēram, 120-480.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The target %1-%2 is outside the template (1-%3).</source>
        <translation>Mērķis %1-%2 ir ārpus matricas (1-%3).</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>There is no template: align reads or load a reference first.</source>
        <translation>Nav matricas: vispirms izlīdziniet nolasījumus vai ielādējiet atsauci.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter a target (for example 120-480) or use the selection.</source>
        <translation>Ievadiet mērķi (piemēram, 120-480) vai izmantojiet atlasi.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>PCR primers are designed around one target: enter a single range.</source>
        <translation>PCR praimerus veido ap vienu mērķi: ievadiet vienu diapazonu.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Design Primers</source>
        <translation>Praimeru veidošana</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Primer3 was not found.</source>
        <translation>Primer3 nav atrasts.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in Alignment → External Tools, or choose its folder there.</source>
        <translation>Primer3 (GPL-2.0-or-later) ir atsevišķa programma, ko ChromaZ palaiž, bet neietver. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: lejupielādējiet to izvēlnē Izlīdzināšana → Ārējās programmas vai izvēlieties tur tā mapi.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>External Tools...</source>
        <translation>Ārējās programmas...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Running Primer3…</source>
        <translation>Darbojas Primer3…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancelled.</source>
        <translation>Atcelts.</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>The template has changed: run the design again.</source>
        <translation>Matrica ir mainījusies: palaidiet veidošanu vēlreiz.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Left primer (5&apos;→3&apos;)</source>
        <translation>Kreisais praimeris (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Right primer (5&apos;→3&apos;)</source>
        <translation>Labais praimeris (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm L / R (°C)</source>
        <translation>Tm K / L (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC L / R (%)</source>
        <translation>GC K / L (%)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Product (bp)</source>
        <translation>Produkts (bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dimers L / R / pair (°C)</source>
        <translation>Dimēri K / L / pāris (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Hairpins L / R (°C)</source>
        <translation>Matadatas K / L (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+30"/>
        <source>Penalty</source>
        <translation>Sods</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C
Self-dimers L any %5 / 3&apos; %6, R any %7 / 3&apos; %8; pair any %9 / 3&apos; %10 °C
3&apos; end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14</source>
        <translation>Kreisais %1 (+), labais %2 (−); produkts %3 bp, produkta Tm %4 °C
Pašdimēri K jebkuri %5 / 3&apos; %6, L jebkuri %7 / 3&apos; %8; pāris jebkuri %9 / 3&apos; %10 °C
3&apos; gala ΔG K %11, L %12 kcal/mol; sodi K %13, L %14</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Primer3 found no primer pairs.</source>
        <translation>Primer3 neatrada praimeru pārus.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n primer pair(s) (best first).</source>
        <translation>
            <numerusform>%n praimeru pāris (labākie vispirms).</numerusform>
            <numerusform>%n praimeru pāri (labākie vispirms).</numerusform>
            <numerusform>%n praimeru pāru (labākie vispirms).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Primer (5&apos;→3&apos;)</source>
        <translation>Praimeris (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Ķēde</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position</source>
        <translation>Pozīcija</translation>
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
        <translation>Dimēri jebkuri / 3&apos; (°C)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>Hairpin (°C)</source>
        <translation>Matadata (°C)</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Reads %1 from %2; 3&apos; end ΔG %3 kcal/mol</source>
        <translation>Nolasa %1 no %2; 3&apos; gala ΔG %3 kcal/mol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>leftwards (reverse strand)</source>
        <translation>pa kreisi (pretējā ķēde)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>rightwards (forward strand)</source>
        <translation>pa labi (tiešā ķēde)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Primer3 found no sequencing primers.</source>
        <translation>Primer3 neatrada sekvencēšanas praimerus.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n sequencing primer(s) (forward reads rightwards, reverse leftwards).</source>
        <translation>
            <numerusform>%n sekvencēšanas praimeris (tiešie nolasa pa labi, pretējie — pa kreisi).</numerusform>
            <numerusform>%n sekvencēšanas praimeri (tiešie nolasa pa labi, pretējie — pa kreisi).</numerusform>
            <numerusform>%n sekvencēšanas praimeru (tiešie nolasa pa labi, pretējie — pa kreisi).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer</source>
        <translation>Praimeris</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Sekvence (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (strand, position)</source>
        <translation>Vietas (virkne, pozīcija)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>3&apos; end ΔG (kcal/mol)</source>
        <translation>3&apos; gala ΔG (kcal/mol)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Notes</source>
        <translation>Piezīmes</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>not checked (Primer3 stopped earlier)</source>
        <translation>nav pārbaudīts (Primer3 apstājās agrāk)</translation>
    </message>
    <message numerus="yes">
        <location line="-236"/>
        <source>Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3&apos; end stability); %n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.</source>
        <translation>
            <numerusform>Atzīmējiet bibliotēkas praimerus pārbaudei ar Primer3 (Tm, GC, pašdimēri, matadata, 3&apos; gala stabilitāte); atzīmēts %n. Saistīšanās vietas uz matricas redzamas uzreiz; atlasiet rindas, lai tās redzētu izlīdzinājumā.</numerusform>
            <numerusform>Atzīmējiet bibliotēkas praimerus pārbaudei ar Primer3 (Tm, GC, pašdimēri, matadata, 3&apos; gala stabilitāte); atzīmēti %n. Saistīšanās vietas uz matricas redzamas uzreiz; atlasiet rindas, lai tās redzētu izlīdzinājumā.</numerusform>
            <numerusform>Atzīmējiet bibliotēkas praimerus pārbaudei ar Primer3 (Tm, GC, pašdimēri, matadata, 3&apos; gala stabilitāte); atzīmēti %n. Saistīšanās vietas uz matricas redzamas uzreiz; atlasiet rindas, lai tās redzētu izlīdzinājumā.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check Ticked</source>
        <translation>🔍 Pārbaudīt atzīmētos</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter the target and press «Design» for PCR primer pairs.</source>
        <translation>Ievadiet mērķi un nospiediet «Veidot», lai iegūtu PCR praimeru pārus.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter the target(s) and press «Design» for sequencing primers.</source>
        <translation>Ievadiet mērķi (vai vairākus) un nospiediet «Veidot», lai iegūtu sekvencēšanas praimerus.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Tick the primers to check in the first column.</source>
        <translation>Pirmajā kolonnā atzīmējiet pārbaudāmos praimerus.</translation>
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
        <translation>nav rezultāta</translation>
    </message>
    <message numerus="yes">
        <location line="+126"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (%2 virkne), %n nesakritība</numerusform>
            <numerusform>%1 (%2 virkne), %n nesakritības</numerusform>
            <numerusform>%1 (%2 virkne), %n nesakritību</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>pretējā</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>tiešā</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No binding site on the template (up to 2 mismatches, the last 8 bases exact)</source>
        <translation>Uz matricas nav saistīšanās vietu (līdz 2 nesakritībām, pēdējās 8 bāzes precīzi)</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%n primer(s) checked</source>
        <translation>
            <numerusform>Pārbaudīts %n praimeris</numerusform>
            <numerusform>Pārbaudīti %n praimeri</numerusform>
            <numerusform>Pārbaudīts %n praimeru</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n not checked (see Notes)</source>
        <translation>
            <numerusform>, %n nav pārbaudīts (sk. «Piezīmes»)</numerusform>
            <numerusform>, %n nav pārbaudīti (sk. «Piezīmes»)</numerusform>
            <numerusform>, %n nav pārbaudīts (sk. «Piezīmes»)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Warning: %1</source>
        <translation>Brīdinājums: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tick to check this primer with Primer3</source>
        <translation>Atzīmējiet, lai pārbaudītu šo praimeri ar Primer3</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>reference</source>
        <translation>atsauce</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>consensus</source>
        <translation>konsenss</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Primer3 %1, %2 %3 (%4), Tm %5 °C</source>
        <translation>Primer3 %1, %2 %3 (%4), Tm %5 °C</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PCR pair %1, product %2 bp</source>
        <translation>PCR pāris %1, produkts %2 bp</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>sequencing primer</source>
        <translation>sekvencēšanas praimeris</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n primer(s) added to the library (%1).</source>
        <translation>
            <numerusform>Bibliotēkai pievienots %n praimeris (%1).</numerusform>
            <numerusform>Bibliotēkai pievienoti %n praimeri (%1).</numerusform>
            <numerusform>Bibliotēkai pievienots %n praimeru (%1).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These primers are already in the library.</source>
        <translation>Šie praimeri jau ir bibliotēkā.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n row(s) copied as tab-separated text.</source>
        <translation>
            <numerusform>Nokopēta %n rinda kā teksts ar tabulācijām.</numerusform>
            <numerusform>Nokopētas %n rindas kā teksts ar tabulācijām.</numerusform>
            <numerusform>Nokopēts %n rindu kā teksts ar tabulācijām.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrimersTab</name>
    <message>
        <location filename="../primerstab.cpp" line="+55"/>
        <source>Add...</source>
        <translation>Pievienot...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add a primer by name and sequence</source>
        <translation>Pievienot praimeri pēc nosaukuma un sekvences</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste</source>
        <translation>Ielīmēt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from the clipboard: lines «name&lt;TAB&gt;sequence» or FASTA</source>
        <translation>Pievienot praimerus no starpliktuves: rindas «nosaukums&lt;TAB&gt;sekvence» vai FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Import FASTA...</source>
        <translation>Importēt FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from a FASTA file</source>
        <translation>Pievienot praimerus no FASTA faila</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export FASTA...</source>
        <translation>Eksportēt FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the selected primers (or all) as FASTA</source>
        <translation>Saglabāt atlasītos praimerus (vai visus) FASTA formātā</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Noņemt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Remove the selected own primers (built-in primers can only be hidden)</source>
        <translation>Noņemt atlasītos paša praimerus (iebūvētos var tikai paslēpt)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Show</source>
        <translation>Rādīt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name</source>
        <translation>Nosaukums</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Sekvence (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Garums</translation>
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
        <translation>Vietas (ats.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Cons)</source>
        <translation>Vietas (kons.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Piezīme</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the binding sites in the «Primer sites» row and use the primer for vector trimming (the Primer3 check uses the selected rows instead)</source>
        <translation>Rādīt saistīšanās vietas rindā «PRAIMERI» un izmantot praimeri vektora apgriešanai (Primer3 pārbaude izmanto atlasītās rindas)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Binding sites: + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact); double-click a row to show its first site</source>
        <translation>Saistīšanās vietas: + tiešā un − pretējā virkne, pozīcijas no 1 (līdz 2 nesakritībām, pēdējās 8 bāzes precīzi); dubultklikšķis uz rindas parāda pirmo vietu</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)</source>
        <translation>Tm pēc tuvākajiem kaimiņiem ar «Tm apstākļi» (izvēlne 🎯 Praimeri)</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Built-in primer (Addgene sequencing primers list): can be hidden, not removed</source>
        <translation>Iebūvēts praimeris (Addgene sekvencēšanas praimeru saraksts): var paslēpt, bet ne noņemt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Added for this session (--primers): not saved</source>
        <translation>Pievienots šai sesijai (--primers): netiek saglabāts</translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (%2 virkne), %n nesakritība</numerusform>
            <numerusform>%1 (%2 virkne), %n nesakritības</numerusform>
            <numerusform>%1 (%2 virkne), %n nesakritību</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>pretējā</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>tiešā</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>built-in</source>
        <translation>iebūvēts</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>built-in: %1</source>
        <translation>iebūvēts: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>this session: %1</source>
        <translation>šī sesija: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n primer(s), %1 shown</source>
        <translation>
            <numerusform>%n praimeris, rādīti %1</numerusform>
            <numerusform>%n praimeri, rādīti %1</numerusform>
            <numerusform>%n praimeru, rādīti %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+43"/>
        <location line="+14"/>
        <location line="+10"/>
        <source>Add Primer</source>
        <translation>Pievienot praimeri</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>5&apos;→3&apos;, IUPAC codes allowed</source>
        <translation>5&apos;→3&apos;, atļauti IUPAC kodi</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Nosaukums:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence:</source>
        <translation>Sekvence:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Piezīme:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N).</source>
        <translation>Ievadiet nosaukumu un sekvenci no IUPAC nukleotīdu kodiem (A C G T R Y S W K M B D H V N).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This primer is already in the library.</source>
        <translation>Šis praimeris jau ir bibliotēkā.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste Primers</source>
        <translation>Ielīmēt praimerus</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The clipboard has no primers: expected lines «name&lt;TAB&gt;sequence» or FASTA.</source>
        <translation>Starpliktuvē nav praimeru: gaidītas rindas «nosaukums&lt;TAB&gt;sekvence» vai FASTA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> · %1 pasted</source>
        <translation> · ielīmēti %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+2"/>
        <source>Import Primers</source>
        <translation>Importēt praimerus</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)</source>
        <translation>FASTA (*.fasta *.fa *.fas *.txt);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be read:
</source>
        <translation>Failu neizdevās nolasīt:
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No primers were found in the file.</source>
        <translation>Failā nav atrasti praimeri.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 of %2 primers added (the others are already in the library).</source>
        <translation>Pievienoti %1 no %2 praimeriem (pārējie jau ir bibliotēkā).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+4"/>
        <source>Export Primers</source>
        <translation>Eksportēt praimerus</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
</source>
        <translation>Failu neizdevās ierakstīt:
</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Remove Primers</source>
        <translation>Noņemt praimerus</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Built-in primers cannot be removed; untick «Show» to hide them.</source>
        <translation>Iebūvētos praimerus nevar noņemt; lai tos paslēptu, noņemiet atzīmi «Rādīt».</translation>
    </message>
</context>
<context>
    <name>SnapGene</name>
    <message>
        <location filename="../snapgene.cpp" line="+128"/>
        <source>The file could not be opened.</source>
        <translation>Failu neizdevās atvērt.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file is larger than 50 MB.</source>
        <translation>Fails ir lielāks par 50 MB.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The file is damaged (a truncated packet header).</source>
        <translation>Fails ir bojāts (nepilnīga paketes galvene).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file is damaged (a packet is longer than the rest of the file).</source>
        <translation>Fails ir bojāts (pakete ir garāka par atlikušo failu).</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+23"/>
        <source>This is not a SnapGene .dna file.</source>
        <translation>Tas nav SnapGene .dna fails.</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>The DNA packet is empty.</source>
        <translation>DNS pakete ir tukša.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>The file has no DNA sequence.</source>
        <translation>Failā nav DNS sekvences.</translation>
    </message>
</context>
<context>
    <name>ToolIO</name>
    <message>
        <location filename="../samalign.cpp" line="+175"/>
        <source>Could not write %1: %2</source>
        <translation>Neizdevās ierakstīt %1: %2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 could not be started (%2): %3</source>
        <translation>Neizdevās palaist %1 (%2): %3</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 stopped unexpectedly%2</source>
        <translation>%1 negaidīti apstājās%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 failed (exit code %2)%3</source>
        <translation>%1 kļūda (izejas kods %2)%3</translation>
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
        <translation>Neighbor-Joining: nesakņots koks, sakņots pie atsauces vai garākā ceļa vidū; UPGMA: sakņots koks, kas pieņem nemainīgu ātrumu</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Jukes–Cantor</source>
        <translation>Džukss–Kantors</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>p-distance</source>
        <translation>p-attālums</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Distance: share of differing bases (p-distance) or its Jukes–Cantor correction for multiple substitutions. Only columns where both sequences have A, C, G or T are compared</source>
        <translation>Attālums: atšķirīgo bāzu daļa (p-attālums) vai tās Džuksa–Kantora korekcija vairākkārtējām aizvietošanām. Salīdzina tikai kolonnas, kur abās sekvencēs ir A, C, G vai T</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Min overlap:</source>
        <translation> Min. pārklāšanās:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> bp</source>
        <translation> bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree</source>
        <translation>Mazākais salīdzināmo kolonnu skaits sekvenču pārim; sekvences ar mazāku pārklāšanos kokā neiekļauj</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reference</source>
        <translation>Atsauce</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reference to the tree and root the Neighbor-Joining tree at it</source>
        <translation>Pievienot kokam atsauci un sakņot Neighbor-Joining koku pie tās</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reads below the line</source>
        <translation>Nolasījumi zem līnijas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reads below the red line (not in the contig), in red</source>
        <translation>Pievienot sarkanā krāsā nolasījumus zem sarkanās līnijas (ārpus kontiga)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📤 Export</source>
        <translation>📤 Eksports</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Newick</source>
        <translation>Kopēt Newick</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Newick...</source>
        <translation>Saglabāt Newick...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Image (PNG, PDF)...</source>
        <translation>Saglabāt attēlu (PNG, PDF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Distance Matrix</source>
        <translation>Kopēt attālumu matricu</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Too many sequences for a tree: %1 (at most %2)</source>
        <translation>Pārāk daudz sekvenču kokam: %1 (ne vairāk kā %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>A tree needs at least 2 sequences that overlap by %n column(s) or more</source>
        <translation>
            <numerusform>Kokam vajag vismaz 2 sekvences, kas pārklājas par %n kolonnu vai vairāk</numerusform>
            <numerusform>Kokam vajag vismaz 2 sekvences, kas pārklājas par %n kolonnām vai vairāk</numerusform>
            <numerusform>Kokam vajag vismaz 2 sekvences, kas pārklājas par %n kolonnām vai vairāk</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n sequence(s)</source>
        <translation>
            <numerusform>%n sekvence</numerusform>
            <numerusform>%n sekvences</numerusform>
            <numerusform>%n sekvenču</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rooted at the reference</source>
        <translation>sakne pie atsauces</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>midpoint root</source>
        <translation>sakne vidū</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>scale: substitutions per site</source>
        <translation>mērogs: aizvietošanas uz pozīciju</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>scale: differences per site</source>
        <translation>mērogs: atšķirības uz pozīciju</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>not in the tree (overlap &lt; %1 bp): %2</source>
        <translation>nav kokā (pārklāšanās &lt; %1 bp): %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Save Tree (Newick)</source>
        <translation>Saglabāt koku (Newick)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Newick (*.nwk *.newick *.tree);;All Files (*)</source>
        <translation>Newick (*.nwk *.newick *.tree);;Visi faili (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+49"/>
        <source>Save Tree</source>
        <translation>Saglabāt koku</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+49"/>
        <source>Could not write %1</source>
        <translation>Neizdevās ierakstīt %1</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Save Tree Image</source>
        <translation>Saglabāt koka attēlu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png);;PDF (*.pdf)</source>
        <translation>PNG attēls (*.png);;PDF (*.pdf)</translation>
    </message>
</context>
<context>
    <name>TreeView</name>
    <message>
        <location line="-203"/>
        <source>Click to show the sequence in the alignment</source>
        <translation>Noklikšķiniet, lai parādītu sekvenci izlīdzinājumā</translation>
    </message>
</context>
<context>
    <name>TrimSettingsDialog</name>
    <message>
        <location filename="../trimsettingsdialog.cpp" line="+12"/>
        <source>Trim Settings</source>
        <translation>Apgriešanas iestatījumi</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings.</source>
        <translation>«✂ Apgriezt pēc kvalitātes» ar šiem iestatījumiem uzreiz apgriež visu nolasījumu zemas kvalitātes galus.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott (error limit)</source>
        <translation>Mott (kļūdu robeža)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred threshold</source>
        <translation>Phred slieksnis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);
Phred threshold cuts bases below the threshold from both ends</source>
        <translation>Mott patur nolasījuma posmu ar labāko kvalitātes līdzsvaru (modificēts Mott algoritms);
Phred slieksnis nogriež no abiem galiem bāzes zem sliekšņa</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Method:</source>
        <translation>Metode:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)</source>
        <translation>Bāzes ar kļūdas varbūtību virs šīs robežas skaitās pret paturamo posmu (0.05 ≈ Phred 13)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error limit:</source>
        <translation>Kļūdu robeža:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Minimum Phred:</source>
        <translation>Minimālais Phred:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> bases</source>
        <translation> bāzes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no limit</source>
        <translation>bez ierobežojuma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads that would become shorter are not trimmed; they are listed in the status bar</source>
        <translation>Nolasījumi, kas kļūtu īsāki, netiek apgriezti; tie ir uzskaitīti statusa joslā</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep reads whole if shorter than:</source>
        <translation>Neapgriezt nolasījumus, kas īsāki par:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim reads when loading</source>
        <translation>Apgriezt nolasījumus ielādējot</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New reads are trimmed with these settings before they are aligned (one Undo step with the loading)</source>
        <translation>Jaunie nolasījumi pirms izlīdzināšanas tiek apgriezti ar šiem iestatījumiem (viens atsaukšanas solis kopā ar ielādi)</translation>
    </message>
</context>
<context>
    <name>VirtualGelDialog</name>
    <message>
        <location filename="../virtualgel.cpp" line="+39"/>
        <source>Virtual Gel — restriction digest</source>
        <translation>Virtuālais gēls — restrikcijas šķelšana</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Select enzymes (up to %3):</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Izvēlieties enzīmus (līdz %3):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter enzymes…</source>
        <translation>Filtrēt enzīmus…</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>%1  (%n cut(s))</source>
        <translation>
            <numerusform>%1  (%n griezums)</numerusform>
            <numerusform>%1  (%n griezumi)</numerusform>
            <numerusform>%1  (%n griezumu)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Circular molecule (plasmid)</source>
        <translation>Cirkulāra molekula (plazmīda)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add undigested lane</source>
        <translation>Pievienot nešķeltu celiņu</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Save gel as PNG…</source>
        <translation>Saglabāt gēlu kā PNG…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Aizvērt</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save gel image</source>
        <translation>Saglabāt gēla attēlu</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Virtual Gel</source>
        <translation>Virtuālais gēls</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not save:
%1</source>
        <translation>Neizdevās saglabāt:
%1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Uncut</source>
        <translation>Nešķelts</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncut: %1 bp
</source>
        <translation>Nešķelts: %1 bp
</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%1 (%n cut(s) at %2): %3 bp
</source>
        <translation>
            <numerusform>%1 (%n griezums pozīcijās %2): %3 bp
</numerusform>
            <numerusform>%1 (%n griezumi pozīcijās %2): %3 bp
</numerusform>
            <numerusform>%1 (%n griezumu pozīcijās %2): %3 bp
</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Only the first %1 selected enzymes are shown.</source>
        <translation>Tiek rādīti tikai pirmie %1 atlasītie enzīmi.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select one or more enzymes in the list.</source>
        <translation>Sarakstā atlasiet vienu vai vairākus enzīmus.</translation>
    </message>
</context>
</TS>
