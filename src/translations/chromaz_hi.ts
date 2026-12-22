<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="hi">
<context>
    <name>Ab1Parser</name>
    <message>
        <location filename="../ab1parser.cpp" line="+101"/>
        <source>Failed to open SCF file</source>
        <translation>SCF फ़ाइल नहीं खुल सकी</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Invalid SCF format</source>
        <translation>अमान्य SCF फ़ॉर्मेट</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Unsupported SCF sample size</source>
        <translation>असमर्थित SCF नमूना आकार</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Corrupt SCF header</source>
        <translation>दूषित SCF हेडर</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Truncated SCF samples</source>
        <translation>SCF नमूने अधूरे हैं</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Truncated SCF bases</source>
        <translation>SCF बेस अधूरे हैं</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>SCF contains no bases</source>
        <translation>SCF फ़ाइल में कोई बेस नहीं है</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to open file</source>
        <translation>फ़ाइल नहीं खुल सकी</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Corrupt ABIF directory</source>
        <translation>दूषित ABIF निर्देशिका</translation>
    </message>
    <message>
        <location line="+109"/>
        <source>No sequence found in AB1 file</source>
        <translation>AB1 फ़ाइल में कोई अनुक्रम नहीं मिला</translation>
    </message>
</context>
<context>
    <name>AlignJob</name>
    <message>
        <location filename="../alignjob.cpp" line="+35"/>
        <source>Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), a shorter reference, or fewer threads.</source>
        <translation>संरेखण के लिए पर्याप्त मेमोरी नहीं है। Wavefront (WFA), Bowtie 2 या minimap2 एल्गोरिदम (इन्हें लोड किया हुआ संदर्भ चाहिए), छोटा संदर्भ या कम थ्रेड इस्तेमाल करें।</translation>
    </message>
    <message>
        <location line="+51"/>
        <location line="+568"/>
        <source>Alignment failed: %1</source>
        <translation>संरेखण विफल रहा: %1</translation>
    </message>
    <message>
        <location line="-533"/>
        <source>The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.</source>
        <translation>यहाँ एक रीड संरेखित करने के लिए एल्गोरिदम %1 को लगभग %2 मेमोरी चाहिए (संदर्भ %3 bp, सबसे लंबा रीड %4 bp), जो %5 की सीमा से अधिक है। Wavefront (WFA), Bowtie 2 या minimap2 एल्गोरिदम (इन्हें लोड किया हुआ संदर्भ चाहिए) या छोटा संदर्भ इस्तेमाल करें।</translation>
    </message>
    <message>
        <location line="+221"/>
        <source>%1 aligns reads to a reference sequence: load one first (Load Reference).</source>
        <translation>%1 रीड को संदर्भ अनुक्रम पर संरेखित करता है: पहले एक संदर्भ लोड करें («संदर्भ लोड करें»)।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.</source>
        <translation>%1 नहीं मिला। इसे इंस्टॉल करें (संरेखण → बाहरी प्रोग्राम…) या कोई दूसरा एल्गोरिदम चुनें।</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.</source>
        <translation>minimap2 %1 बहुत पुराना है: संस्करण 2.%2 या नया चाहिए — minimap2 अपडेट करें।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unknown version)</source>
        <translation>(संस्करण अज्ञात)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The %1 preset needs minimap2 2.%2 or later (installed: %3).</source>
        <translation>प्रीसेट %1 के लिए minimap2 2.%2 या नया चाहिए (इंस्टॉल है: %3)।</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>%1 failed.</source>
        <translation>%1 विफल रहा।</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>%1: %2 aligned, %3 not aligned</source>
        <translation>%1: %2 संरेखित, %3 संरेखित नहीं</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n long read(s) clipped at the reference ends</source>
        <translation>
            <numerusform>; %n लंबा रीड संदर्भ के सिरों पर काटा गया</numerusform>
            <numerusform>; %n लंबे रीड संदर्भ के सिरों पर काटे गए</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Alignment failed.</source>
        <translation>संरेखण विफल रहा।</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Choosing seed orientation</source>
        <translation>सीड रीड की दिशा चुनी जा रही है</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>threads limited to %1 to fit the memory budget</source>
        <translation>मेमोरी में समाने के लिए थ्रेड %1 तक सीमित किए गए</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Progressive multiple alignment</source>
        <translation>प्रोग्रेसिव बहु-अनुक्रम संरेखण</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The progressive multiple alignment failed.</source>
        <translation>प्रोग्रेसिव बहु-अनुक्रम संरेखण विफल रहा।</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Aligning reads</source>
        <translation>रीड संरेखित किए जा रहे हैं</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Refining consensus (round %1)</source>
        <translation>कंसेंसस सुधारा जा रहा है (चक्र %1)</translation>
    </message>
    <message numerus="yes">
        <location line="+46"/>
        <source>Contig %1, %n read(s) left: %2</source>
        <translation>
            <numerusform>कॉन्टिग %1, %n रीड शेष: %2</numerusform>
            <numerusform>कॉन्टिग %1, %n रीड शेष: %2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BookmarksTab</name>
    <message>
        <location filename="../bookmarkstab.cpp" line="+23"/>
        <source>Delete</source>
        <translation>हटाएँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete the selected bookmarks (Delete)</source>
        <translation>चुने हुए बुकमार्क हटाएँ (Delete)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Position</source>
        <translation>स्थिति</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>लंबाई</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>टिप्पणी</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>With a user reference a bookmark follows its reference positions after re-alignment; with the automatic contig it stays in its column and may move. Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.</source>
        <translation>अपने संदर्भ के साथ बुकमार्क दोबारा संरेखण के बाद अपनी संदर्भ स्थितियों के साथ चलता है; स्वचालित कॉन्टिग के साथ वह अपने कॉलम में रहता है और खिसक सकता है। Ctrl+B — लगाएँ या हटाएँ, F2 — टिप्पणी, Ctrl+Alt+→ / ← — अगला और पिछला।</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No bookmarks (Ctrl+B sets one on the selection)</source>
        <translation>कोई बुकमार्क नहीं (Ctrl+B चयन पर बुकमार्क लगाता है)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n bookmark(s)</source>
        <translation>
            <numerusform>%n बुकमार्क</numerusform>
            <numerusform>%n बुकमार्क</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>Bowtie2</name>
    <message>
        <location filename="../bowtie2.cpp" line="+86"/>
        <source>Bowtie 2 was not found (bowtie2-align-s and bowtie2-build-s).</source>
        <translation>Bowtie 2 नहीं मिला (bowtie2-align-s और bowtie2-build-s)।</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not create a temporary folder for Bowtie 2: %1</source>
        <translation>Bowtie 2 के लिए अस्थायी फ़ोल्डर नहीं बन सका: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2: building index</source>
        <translation>Bowtie 2: इंडेक्स बनाया जा रहा है</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bowtie 2: aligning reads</source>
        <translation>Bowtie 2: रीड संरेखित किए जा रहे हैं</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2 did not write its result (%1).</source>
        <translation>Bowtie 2 ने अपना परिणाम नहीं लिखा (%1)।</translation>
    </message>
</context>
<context>
    <name>ContigWidget</name>
    <message>
        <location filename="../contigwidget.cpp" line="+101"/>
        <source>sequence is too short</source>
        <translation>अनुक्रम बहुत छोटा है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>only unambiguous A/C/G/T bases are supported</source>
        <translation>केवल स्पष्ट बेस A/C/G/T समर्थित हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>primer concentration is not set</source>
        <translation>प्राइमर सांद्रता सेट नहीं है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>salt concentration is not set</source>
        <translation>लवण सांद्रता सेट नहीं है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unsupported dinucleotide</source>
        <translation>असमर्थित डाइन्यूक्लियोटाइड</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>thermodynamic model is not applicable</source>
        <translation>ऊष्मागतिक मॉडल लागू नहीं होता</translation>
    </message>
    <message>
        <location line="+413"/>
        <source>Restriction Enzymes</source>
        <translation>प्रतिबंध एंजाइम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No restriction enzymes loaded in database.</source>
        <translation>डेटाबेस में कोई प्रतिबंध एंजाइम लोड नहीं है।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select Restriction Enzymes to Display</source>
        <translation>दिखाने के लिए प्रतिबंध एंजाइम चुनें</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Filter:</source>
        <translation>🔍 फ़िल्टर:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)...</source>
        <translation>एंजाइम का नाम या उपनाम लिखें (जैसे EcoRI, PsiI, BamHI)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> Count sites in:</source>
        <translation> स्थल गिनें:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+3062"/>
        <location line="+1388"/>
        <source>Consensus</source>
        <translation>कंसेंसस</translation>
    </message>
    <message>
        <location line="-4449"/>
        <location line="+4449"/>
        <location line="+552"/>
        <source>Reference</source>
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="-4996"/>
        <source>Enzyme</source>
        <translation>एंजाइम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Site</source>
        <translation>स्थल</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites</source>
        <translation>स्थल संख्या</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Selected: &lt;b&gt;%1&lt;/b&gt; / %2 enzymes</source>
        <translation>चुने गए: &lt;b&gt;%1&lt;/b&gt; / %2 एंजाइम</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Check All</source>
        <translation>सभी चुनें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncheck All</source>
        <translation>सभी हटाएँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Invert</source>
        <translation>उलटें</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Unique cutters</source>
        <translation>एक बार काटने वाले</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Two cutters</source>
        <translation>दो बार काटने वाले</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Non-cutters</source>
        <translation>न काटने वाले</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Site ≥ 6 bp</source>
        <translation>स्थल ≥ 6 bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)</source>
        <translation>केवल वे चुने हुए एंजाइम रखें जिनके स्थल में कम से कम 6 निश्चित बेस हों («एक बार काटने वाले» के बाद: 6+ स्थल वाले एकल-कट एंजाइम)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set:</source>
        <translation>सेट:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>— choose a saved set —</source>
        <translation>— सहेजा हुआ सेट चुनें —</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save as...</source>
        <translation>इस रूप में सहेजें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>हटाएँ</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save Enzyme Set</source>
        <translation>एंजाइम सेट सहेजें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name of the set:</source>
        <translation>सेट का नाम:</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Apply</source>
        <translation>लागू करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1052"/>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <location line="-422"/>
        <source>selected ORF</source>
        <translation>चुना गया ORF</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Sequence &amp; Protein Properties</source>
        <translation>अनुक्रम और प्रोटीन गुण</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Length:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC Content:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT Content:&lt;/b&gt; %3%</source>
        <translation>&lt;b&gt;लंबाई:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC मात्रा:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT मात्रा:&lt;/b&gt; %3%</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tm, Wallace rule:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); intended for &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC formula:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)&lt;/span&gt;</source>
        <translation>&lt;b&gt;Tm, वॉलेस नियम:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); &amp;lt; 14 nt के लिए)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC सूत्र:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; ≥ 14 nt के लिए)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amount</source>
        <translation>मात्रा</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (कृत्रिम ओलिगो)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-फ़ॉस्फ़ेट</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-ट्राइफ़ॉस्फ़ेट (ट्रांसक्राइब्ड RNA)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧮 Open in Calculators</source>
        <translation>🧮 कैलकुलेटर में खोलें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)</source>
        <translation>इस अनुक्रम के साथ प्रयोगशाला कैलकुलेटर खोलें (तनुकरण, लाइगेशन, असेंबली, अवशोषण…)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>5&apos; end:</source>
        <translation>5&apos; सिरा:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Not available: the selection has characters other than IUPAC nucleotide codes.</source>
        <translation>उपलब्ध नहीं: चयन में ऐसे अक्षर हैं जो IUPAC न्यूक्लियोटाइड कोड नहीं हैं।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Molecular weight:&lt;/b&gt; single strand %1 g/mol, double strand %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</source>
        <translation>&lt;b&gt;आणविक भार:&lt;/b&gt; एकल स्ट्रैंड %1 g/mol, दोहरा स्ट्रैंड %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (एकल स्ट्रैंड, बेस संरचना से): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)</source>
        <translation>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 प्रतियाँ (एकल स्ट्रैंड); %3 pmol = %4 प्रतियाँ (दोहरा स्ट्रैंड)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Nucleotide Sequence (with 1-based coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;न्यूक्लियोटाइड अनुक्रम (निर्देशांक 1 से):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations</source>
        <translation>निकटतम-पड़ोसी Tm (SantaLucia 1998): लवण और प्राइमर सांद्रता दर्ज करें</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Na⁺ / K⁺ concentration:</source>
        <translation>Na⁺ / K⁺ सांद्रता:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺ concentration (optional):</source>
        <translation>Mg²⁺ सांद्रता (वैकल्पिक):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer concentration:</source>
        <translation>प्राइमर सांद्रता:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate.</source>
        <translation>गणना के लिए Na⁺ (या Mg²⁺) और प्राइमर सांद्रता दर्ज करें।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not available: %1</source>
        <translation>उपलब्ध नहीं: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;br&gt;&lt;i&gt;Self-complementary sequence (symmetry correction applied).&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;स्व-पूरक अनुक्रम (सममिति सुधार लागू)।&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;br&gt;&lt;i&gt;The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;निकटतम-पड़ोसी मॉडल लगभग 60 nt तक के ओलिगोन्यूक्लियोटाइड के लिए विश्वसनीय है।&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Tm (nearest-neighbor): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Monovalent-equivalent cation concentration: %5 mM%6</source>
        <translation>&lt;b&gt;Tm (निकटतम-पड़ोसी): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (लवण-संशोधित), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;एकसंयोजी धनायन समतुल्य सांद्रता: %5 mM%6</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>&lt;b&gt;GC Content Profile&lt;/b&gt; (Sliding window: %1 bp, baseline: 50%):</source>
        <translation>&lt;b&gt;GC मात्रा प्रोफ़ाइल&lt;/b&gt; (खिसकती विंडो: %1 bp, आधार रेखा: 50%):</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🧬 Nucleotide Properties</source>
        <translation>🧬 न्यूक्लियोटाइड गुण</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Translated Length:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molecular Weight:&lt;/b&gt; %2 Da (~%3 kDa)</source>
        <translation>&lt;b&gt;अनूदित लंबाई:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;आणविक भार:&lt;/b&gt; %2 Da (~%3 kDa)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Charge at pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK values, as ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) with all Cys in cystines, %4 with all Cys reduced &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)&lt;/span&gt;</source>
        <translation>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;pH 7 पर आवेश:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK मान, जैसे ExPASy Compute pI/Mw में)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; सभी Cys सिस्टीन में हों तो %3 L/(mol·cm), सभी Cys अपचयित हों तो %4 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, सिस्टीन 125; Pace et al. 1995)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;br&gt;&lt;b&gt;Composition:&lt;/b&gt; </source>
        <translation>&lt;br&gt;&lt;b&gt;संरचना:&lt;/b&gt; </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Protein Sequence (%1, N- to C-terminus, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;प्रोटीन अनुक्रम (%1, N- से C-सिरे तक, निर्देशांकों सहित):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Translated Protein Sequence (Frame +1, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;अनूदित प्रोटीन अनुक्रम (फ़्रेम +1, निर्देशांकों सहित):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Kyte-Doolittle Hydrophobicity Profile&lt;/b&gt; (Window: %1 aa, neutral: 0.0):</source>
        <translation>&lt;b&gt;काइट-डूलिटल जलविरागिता प्रोफ़ाइल&lt;/b&gt; (विंडो: %1 aa, तटस्थ: 0.0):</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▲ Hydrophobic</source>
        <translation>▲ जलविरागी</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>▼ Hydrophilic</source>
        <translation>▼ जलरागी</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧪 Protein Properties (%1)</source>
        <translation>🧪 प्रोटीन गुण (%1)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🧪 Protein Properties (Frame +1)</source>
        <translation>🧪 प्रोटीन गुण (फ़्रेम +1)</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped</source>
        <translation>GenBank: संदर्भ के %1 एनोटेशन स्थानांतरित, कंसेंसस से केवल आंशिक रूप से ढके %2 छोड़े गए</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>GenBank: %1 reference features transferred</source>
        <translation>GenBank: संदर्भ के %1 एनोटेशन स्थानांतरित</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export GenBank File</source>
        <translation>GenBank फ़ाइल निर्यात करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GenBank Files (*.gb *.gbk);;All Files (*)</source>
        <translation>GenBank फ़ाइलें (*.gb *.gbk);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export GenBank</source>
        <translation>GenBank निर्यात</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>कुछ निर्यात नहीं हुआ: कंसेंसस अनुक्रम नहीं है या फ़ाइल नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print &amp; Export Alignment Report</source>
        <translation>संरेखण रिपोर्ट प्रिंट और निर्यात करें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Output Target</source>
        <translation>आउटपुट लक्ष्य</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as PDF Document (*.pdf)</source>
        <translation>PDF दस्तावेज़ के रूप में सहेजें (*.pdf)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send to System / Physical Printer</source>
        <translation>सिस्टम / भौतिक प्रिंटर पर भेजें</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+3799"/>
        <source>Browse...</source>
        <translation>ब्राउज़ करें...</translation>
    </message>
    <message>
        <location line="-3791"/>
        <location line="+82"/>
        <location line="+5"/>
        <source>Export PDF Report</source>
        <translation>PDF रिपोर्ट निर्यात करें</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>PDF Files (*.pdf)</source>
        <translation>PDF फ़ाइलें (*.pdf)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Included Content</source>
        <translation>शामिल सामग्री</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Print chromatogram peak curves (Traces)</source>
        <translation>क्रोमैटोग्राम पीक वक्र प्रिंट करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print Phred quality bars</source>
        <translation>Phred गुणवत्ता पट्टियाँ प्रिंट करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print translated amino acid frames (ORF A &amp;&amp; B)</source>
        <translation>अनूदित अमीनो अम्ल फ़्रेम प्रिंट करें (ORF A और B)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Reference sequence</source>
        <translation>संदर्भ अनुक्रम शामिल करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Consensus sequence</source>
        <translation>कंसेंसस अनुक्रम शामिल करें</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bases per line / block:</source>
        <translation>प्रति पंक्ति / ब्लॉक बेस:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Full Report (Traces + ORFs)</source>
        <translation>पूरी रिपोर्ट (क्रोमैटोग्राम + ORF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequences Only (Compact)</source>
        <translation>केवल अनुक्रम (संक्षिप्त)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Print / Export</source>
        <translation>प्रिंट / निर्यात</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a file name for the PDF report.</source>
        <translation>PDF रिपोर्ट के लिए फ़ाइल नाम दर्ज करें।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The PDF report could not be written to:
</source>
        <translation>PDF रिपोर्ट यहाँ नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
Check that the folder exists and is writable, and that the file is not open in another program.</source>
        <translation>
जाँचें कि फ़ोल्डर मौजूद है और उसमें लिखा जा सकता है, और फ़ाइल किसी दूसरे प्रोग्राम में खुली नहीं है।</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Export Completed</source>
        <translation>निर्यात पूरा हुआ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>PDF report successfully generated:
</source>
        <translation>PDF रिपोर्ट बन गई:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print</source>
        <translation>प्रिंट</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The report could not be sent to the printer.</source>
        <translation>रिपोर्ट प्रिंटर पर नहीं भेजी जा सकी।</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Block %1 (Bases %2 - %3)</source>
        <translation>ब्लॉक %1 (बेस %2 - %3)</translation>
    </message>
    <message>
        <location line="+312"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, त्रुटि सीमा %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred &lt; %1</source>
        <translation>Phred &lt; %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quality trimming (%1): %2 of %3 reads trimmed</source>
        <translation>गुणवत्ता ट्रिमिंग (%1): %3 में से %2 रीड ट्रिम किए गए</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>; kept whole (would be shorter than %1 bases): %2</source>
        <translation>; पूरे रखे गए (%1 बेस से छोटे हो जाते): %2</translation>
    </message>
    <message>
        <location line="+180"/>
        <source>The file could not be opened for writing: %1</source>
        <translation>फ़ाइल लिखने के लिए नहीं खुल सकी: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The project is too large to save: %1 MB of data, the limit is %2 MB. Remove some reads (for example, those not included in the contig) and try again.</source>
        <translation>प्रोजेक्ट सहेजने के लिए बहुत बड़ा है: %1 MB डेटा, सीमा %2 MB है। कुछ रीड हटाएँ (जैसे जो कॉन्टिग में शामिल नहीं हैं) और फिर कोशिश करें।</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The project data could not be compressed within the size limit.</source>
        <translation>प्रोजेक्ट डेटा को आकार सीमा के भीतर संपीड़ित नहीं किया जा सका।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Writing failed: %1</source>
        <translation>लिखना विफल रहा: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be saved: %1</source>
        <translation>फ़ाइल सहेजी नहीं जा सकी: %1</translation>
    </message>
    <message>
        <location line="+460"/>
        <source> · PH: %1</source>
        <translation> · PH: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: low Q (%1)</source>
        <translation> · PH: कम Q (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: outside region</source>
        <translation> · PH: क्षेत्र से बाहर</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: no trace</source>
        <translation> · PH: क्रोमैटोग्राम नहीं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: not aligned</source>
        <translation> · PH: संरेखित नहीं</translation>
    </message>
    <message>
        <location line="+698"/>
        <location line="+4"/>
        <location line="+17"/>
        <source>Virtual Gel</source>
        <translation>वर्चुअल जेल</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>There is no consensus sequence yet. Open and align reads first.</source>
        <translation>अभी कोई कंसेंसस अनुक्रम नहीं है। पहले रीड खोलें और संरेखित करें।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No restriction enzymes loaded in the database.</source>
        <translation>डेटाबेस में कोई प्रतिबंध एंजाइम लोड नहीं है।</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>None of the loaded enzymes cuts the consensus sequence.</source>
        <translation>लोड किए गए एंजाइमों में से कोई भी कंसेंसस अनुक्रम को नहीं काटता।</translation>
    </message>
    <message>
        <location line="+352"/>
        <source>%1 %2 aa%3</source>
        <translation>%1 %2 aa%3</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>, partial</source>
        <translation>, अधूरा</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⛔ Sequences below not included in contig (Identity &lt; %1%)</source>
        <translation>⛔ नीचे के अनुक्रम कॉन्टिग में शामिल नहीं हैं (समानता &lt; %1%)</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>CONTIG (Auto):</source>
        <translation>कॉन्टिग (स्वचालित):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>REF (FASTA):</source>
        <translation>संदर्भ (FASTA):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>CONSENSUS:</source>
        <translation>कंसेंसस:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>FEATURES:</source>
        <translation>एनोटेशन:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PRIMERS:</source>
        <translation>प्राइमर:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>ORFs (ref):</source>
        <translation>ORF (संदर्भ):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ORFs (cons):</source>
        <translation>ORF (कंसेंसस):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ORF %1 %2%3:</source>
        <translation>ORF %1 %2%3:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>not aligned</source>
        <translation>संरेखित नहीं</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Not aligned to the reference (placed without gaps at its start)</source>
        <translation>संदर्भ पर संरेखित नहीं (उसकी शुरुआत में बिना गैप के रखा गया)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Identity %1%%2</source>
        <translation>समानता %1%%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, reverse complement</source>
        <translation>, रिवर्स कॉम्प्लिमेंट</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not included in the contig</source>
        <translation>कॉन्टिग में शामिल नहीं</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 bases beyond the reference end were clipped</source>
        <translation>संदर्भ के अंत से आगे के %1 बेस काटे गए</translation>
    </message>
    <message>
        <location line="+289"/>
        <source>Copy Selection as Image</source>
        <translation>चयन को छवि के रूप में कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is too large to copy as an image at this zoom level.
Zoom out or select fewer columns and try again.</source>
        <translation>इस ज़ूम पर चयन छवि के रूप में कॉपी करने के लिए बहुत बड़ा है।
ज़ूम घटाएँ या कम कॉलम चुनें और फिर कोशिश करें।</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Select Feature</source>
        <translation>एनोटेशन चुनें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Feature Sequence</source>
        <translation>📋 एनोटेशन का अनुक्रम कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧪 Translate Feature</source>
        <translation>🧪 एनोटेशन का अनुवाद करें</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>▭ Select Whole Sequence (Ctrl+A)</source>
        <translation>▭ पूरा अनुक्रम चुनें (Ctrl+A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Copy Sequence (Ctrl+C)</source>
        <translation>📋 अनुक्रम कॉपी करें (Ctrl+C)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 चयन को छवि के रूप में कॉपी करें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 चयन को PDF में निर्यात करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 चयन को PNG (300 dpi) में निर्यात करें...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Send to NCBI BLASTp</source>
        <translation>🔍 NCBI BLASTp पर भेजें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔍 Send to NCBI BLASTn</source>
        <translation>🔍 NCBI BLASTn पर भेजें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📊 Sequence &amp;&amp; Protein Properties</source>
        <translation>📊 अनुक्रम और प्रोटीन गुण</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 प्राइमर डिज़ाइन करें...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔊 Read Sequence Aloud</source>
        <translation>🔊 अनुक्रम पढ़कर सुनाएँ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🔇 Stop Reading</source>
        <translation>🔇 पढ़ना रोकें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🎙 Voice</source>
        <translation>🎙 आवाज़</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>⏱ Speech Speed</source>
        <translation>⏱ बोलने की गति</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (बहुत धीमी)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (धीमी)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (सामान्य)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (और तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (बहुत तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (दोगुनी)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF रिपोर्ट / प्रिंट...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 एनोटेशन सहित GenBank निर्यात करें (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>👁 Hide Restriction Sites</source>
        <translation>👁 प्रतिबंध स्थल छिपाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>👁 Show Restriction Sites</source>
        <translation>👁 प्रतिबंध स्थल दिखाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Select Enzymes to Display...</source>
        <translation>⚙ दिखाने के लिए एंजाइम चुनें...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 वर्चुअल जेल...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✂️ Trim Vector Primers (M13/T7/SP6)</source>
        <translation>✂️ वेक्टर प्राइमर ट्रिम करें (M13/T7/SP6)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🔄 Revert to Forward Strand</source>
        <translation>🔄 फ़ॉरवर्ड स्ट्रैंड पर लौटें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔄 Convert to Reverse Complement</source>
        <translation>🔄 रिवर्स कॉम्प्लिमेंट में बदलें</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>❌ Delete Track</source>
        <translation>❌ ट्रैक हटाएँ</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>%1%2%3 (%4 strand), %5 bp</source>
        <translation>%1%2%3 (%4 स्ट्रैंड), %5 bp</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>feature %1</source>
        <translation>एनोटेशन %1</translation>
    </message>
    <message>
        <location line="+230"/>
        <source>5&apos;-%1-3&apos; (%2 nt)</source>
        <translation>5&apos;-%1-3&apos; (%2 nt)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 %2..%3, %4 strand</source>
        <translation>%1 %2..%3, %4 स्ट्रैंड</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exact match</source>
        <translation>पूर्ण मिलान</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n mismatch(es)</source>
        <translation>
            <numerusform>%n बेमेल</numerusform>
            <numerusform>%n बेमेल</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</source>
        <translation>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, प्राइमर %4 nM)</translation>
    </message>
    <message>
        <location line="+114"/>
        <source>ORF %1 on the reference
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>संदर्भ पर ORF %1
%2..%3 (%4 स्ट्रैंड)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ORF %1 on the consensus
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>कंसेंसस पर ORF %1
%2..%3 (%4 स्ट्रैंड)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>, partial (no stop codon before the end)</source>
        <translation>, अधूरा (अंत से पहले कोई स्टॉप कोडॉन नहीं)</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Enter a position, a column (c1234) or a feature name.</source>
        <translation>कोई स्थिति, कॉलम (c1234) या एनोटेशन का नाम दर्ज करें।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Column %1 is outside the alignment (1–%2).</source>
        <translation>कॉलम %1 संरेखण से बाहर है (1–%2)।</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Position %1 is outside the reference (1–%2).</source>
        <translation>स्थिति %1 संदर्भ से बाहर है (1–%2)।</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position %1 is outside the consensus (1–%2).</source>
        <translation>स्थिति %1 कंसेंसस से बाहर है (1–%2)।</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>«%1» is neither a position nor a feature of the reference.</source>
        <translation>«%1» न तो संदर्भ की कोई स्थिति है, न कोई एनोटेशन।</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Ref %1..%2</source>
        <translation>संदर्भ %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref %1</source>
        <translation>संदर्भ %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>col %1..%2</source>
        <translation>कॉलम %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>col %1</source>
        <translation>कॉलम %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bookmark added: %1</source>
        <translation>बुकमार्क जोड़ा गया: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Bookmark removed: %1</source>
        <translation>बुकमार्क हटाया गया: %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Select a range (or point at a column) to set a bookmark</source>
        <translation>बुकमार्क लगाने के लिए कोई हिस्सा चुनें (या किसी कॉलम पर इंगित करें)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>No bookmark here</source>
        <translation>यहाँ कोई बुकमार्क नहीं है</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bookmark Note</source>
        <translation>बुकमार्क टिप्पणी</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bookmark %1 of %2: %3%4</source>
        <translation>बुकमार्क %1 / %2: %3%4</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+9"/>
        <source>No bookmarks</source>
        <translation>कोई बुकमार्क नहीं</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1 of %2 reads have no quality values: Q20 written</source>
        <translation>%2 में से %1 रीड में गुणवत्ता मान नहीं हैं: Q20 लिखा गया</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>The PDF file could not be opened for writing.</source>
        <translation>PDF फ़ाइल लिखने के लिए नहीं खुल सकी।</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The image would be %1 × %2 pixels; select fewer columns or zoom out.</source>
        <translation>छवि %1 × %2 पिक्सेल की होगी; कम कॉलम चुनें या ज़ूम घटाएँ।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not enough memory for the image.</source>
        <translation>छवि के लिए पर्याप्त मेमोरी नहीं है।</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The PNG file could not be written.</source>
        <translation>PNG फ़ाइल नहीं लिखी जा सकी।</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+37"/>
        <source>Export Selection as PDF</source>
        <translation>चयन को PDF में निर्यात करें</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Export Selection as PNG (300 dpi)</source>
        <translation>चयन को PNG (300 dpi) में निर्यात करें</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File:</source>
        <translation>फ़ाइल:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the selected read (header rows and this read)</source>
        <translation>केवल चुना हुआ रीड (हेडर पंक्तियाँ और यह रीड)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Columns %1–%2</source>
        <translation>कॉलम %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No selection: the whole alignment</source>
        <translation>कोई चयन नहीं: पूरा संरेखण</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Export Selection as PNG</source>
        <translation>चयन को PNG में निर्यात करें</translation>
    </message>
</context>
<context>
    <name>DifferencesTab</name>
    <message>
        <location filename="../differencestab.cpp" line="+45"/>
        <source>insertion</source>
        <translation>इंसर्शन</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletion</source>
        <translation>डिलीशन</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ambiguous</source>
        <translation>अस्पष्ट</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no coverage</source>
        <translation>कवरेज नहीं</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hide no-coverage</source>
        <translation>बिना कवरेज छिपाएँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide the regions of the reference that no read covers</source>
        <translation>संदर्भ के वे क्षेत्र छिपाएँ जिन्हें कोई रीड नहीं ढकता</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only in features</source>
        <translation>केवल एनोटेशन में</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only differences inside the annotated features of the reference</source>
        <translation>केवल संदर्भ के एनोटेशन के भीतर के अंतर दिखाएँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export TSV...</source>
        <translation>TSV निर्यात करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the selected rows (or all shown rows) as tab-separated text</source>
        <translation>चुनी हुई पंक्तियाँ (या सभी दिखाई गई) टैब से अलग किए गए पाठ के रूप में कॉपी करें</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Load a reference sequence (🎯 Load Reference Sequence) to see where the consensus differs from it: substitutions, insertions, deletions, ambiguous bases and regions without reads.</source>
        <translation>संदर्भ अनुक्रम लोड करें (🎯 संदर्भ लोड करें...) ताकि दिखे कि कंसेंसस उससे कहाँ अलग है: प्रतिस्थापन, इंसर्शन, डिलीशन, अस्पष्ट बेस और बिना रीड वाले क्षेत्र।</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Position</source>
        <translation>स्थिति</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>प्रकार</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref</source>
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>कंसेंसस</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Depth</source>
        <translation>गहराई</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support +</source>
        <translation>समर्थन +</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support −</source>
        <translation>समर्थन −</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>औसत Q</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cons Q</source>
        <translation>कंसेंसस Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Feature</source>
        <translation>एनोटेशन</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Effect</source>
        <translation>प्रभाव</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in forward orientation that show the consensus allele</source>
        <translation>फ़ॉरवर्ड दिशा के रीड जो कंसेंसस एलील दिखाते हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in reverse orientation that show the consensus allele</source>
        <translation>रिवर्स दिशा के रीड जो कंसेंसस एलील दिखाते हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mean Phred quality of these bases (deletion: of the neighbouring bases)</source>
        <translation>इन बेस की औसत Phred गुणवत्ता (डिलीशन के लिए: पड़ोसी बेस की)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus quality (the weight of the call minus its strongest rival)</source>
        <translation>कंसेंसस गुणवत्ता (चुने गए बेस का भार घटा सबसे मज़बूत प्रतिद्वंद्वी का भार)</translation>
    </message>
    <message numerus="yes">
        <location line="+35"/>
        <source>%n difference(s)</source>
        <translation>
            <numerusform>%n अंतर</numerusform>
            <numerusform>%n अंतर</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n uncovered region(s)</source>
        <translation>
            <numerusform>, %n बिना कवरेज क्षेत्र</numerusform>
            <numerusform>, %n बिना कवरेज क्षेत्र</numerusform>
        </translation>
    </message>
    <message>
        <location line="+53"/>
        <source> · %1 shown</source>
        <translation> · %1 दिखाए गए</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+2"/>
        <source>Export Differences</source>
        <translation>अंतर निर्यात करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>फ़ाइल नहीं लिखी जा सकी:
%1</translation>
    </message>
</context>
<context>
    <name>ExternalTools</name>
    <message>
        <location filename="../externaltools.cpp" line="+33"/>
        <source>bowtie2-align-s and bowtie2-build-s</source>
        <translation>bowtie2-align-s और bowtie2-build-s</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>primer3_core and its primer3_config folder</source>
        <translation>primer3_core और उसका primer3_config फ़ोल्डर</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>version 2.%1 or later is needed — update minimap2</source>
        <translation>संस्करण 2.%1 या नया चाहिए — minimap2 अपडेट करें</translation>
    </message>
    <message>
        <location line="+171"/>
        <location line="+22"/>
        <source>Could not read %1: %2</source>
        <translation>%1 पढ़ा नहीं जा सका: %2</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Could not read %1</source>
        <translation>%1 पढ़ा नहीं जा सका</translation>
    </message>
    <message>
        <location line="-146"/>
        <source>Could not replace %1 (is the program running?)</source>
        <translation>%1 बदला नहीं जा सका (क्या प्रोग्राम चल रहा है?)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not copy %1 to %2</source>
        <translation>%1 को %2 में कॉपी नहीं किया जा सका</translation>
    </message>
    <message>
        <location line="+162"/>
        <source>The downloaded archive does not contain %1.</source>
        <translation>डाउनलोड किए गए आर्काइव में %1 नहीं है।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The downloaded archive does not contain the folder %1.</source>
        <translation>डाउनलोड किए गए आर्काइव में %1 फ़ोल्डर नहीं है।</translation>
    </message>
    <message>
        <location line="-177"/>
        <source>Could not create %1</source>
        <translation>%1 नहीं बनाया जा सका</translation>
    </message>
    <message>
        <location line="+196"/>
        <source>No download is available for %1.</source>
        <translation>%1 के लिए कोई डाउनलोड उपलब्ध नहीं है।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only https downloads are allowed.</source>
        <translation>केवल https डाउनलोड की अनुमति है।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data folder of ChromaZ is not available.</source>
        <translation>ChromaZ का डेटा फ़ोल्डर उपलब्ध नहीं है।</translation>
    </message>
    <message>
        <location line="-45"/>
        <location line="+50"/>
        <source>Could not create a temporary folder: %1</source>
        <translation>अस्थायी फ़ोल्डर नहीं बन सका: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Downloading %1 %2…</source>
        <translation>%1 %2 डाउनलोड हो रहा है…</translation>
    </message>
    <message>
        <location line="-185"/>
        <source>The download failed. Check the internet connection.
%1</source>
        <translation>डाउनलोड विफल रहा। इंटरनेट कनेक्शन जाँचें।
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). Download the package in a browser from %1 instead, unpack it and choose its folder with Browse.</source>
        <translation>डाउनलोड के लिए Windows के curl.exe और tar.exe चाहिए (Windows 10 संस्करण 1803 या नया)। इसके बजाय पैकेज ब्राउज़र में %1 से डाउनलोड करें, उसे अनपैक करें और «ब्राउज़ करें» से उसका फ़ोल्डर चुनें।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The download needs the curl and tar programs of the system. Install them, or download the package in a browser from %1, unpack it and choose its folder with Browse.</source>
        <translation>डाउनलोड के लिए सिस्टम के curl और tar प्रोग्राम चाहिए। उन्हें इंस्टॉल करें, या पैकेज ब्राउज़र में %1 से डाउनलोड करें, उसे अनपैक करें और «ब्राउज़ करें» से उसका फ़ोल्डर चुनें।</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>The list of plugins could not be read: %1</source>
        <translation>प्लगइन सूची पढ़ी नहीं जा सकी: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>unknown format — a newer version of ChromaZ is needed</source>
        <translation>अज्ञात फ़ॉर्मैट — ChromaZ का नया संस्करण चाहिए</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bad release name</source>
        <translation>रिलीज़ का नाम गलत है</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>no %1 package for this system</source>
        <translation>इस सिस्टम के लिए %1 पैकेज नहीं है</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>bad entry for %1</source>
        <translation>%1 की प्रविष्टि गलत है</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not in the list</source>
        <translation>%1 सूची में नहीं है</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Checking the downloaded file…</source>
        <translation>डाउनलोड की गई फ़ाइल जाँची जा रही है…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). Nothing was installed.</source>
        <translation>डाउनलोड की गई फ़ाइल दूषित है या अपेक्षित फ़ाइल नहीं है (SHA-256 %2 के बजाय %1)। कुछ भी इंस्टॉल नहीं हुआ।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unpacking…</source>
        <translation>अनपैक हो रहा है…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not create a temporary folder.</source>
        <translation>अस्थायी फ़ोल्डर नहीं बन सका।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not unpack the archive.
%1</source>
        <translation>आर्काइव अनपैक नहीं हो सका।
%1</translation>
    </message>
</context>
<context>
    <name>ExternalToolsDialog</name>
    <message>
        <location filename="../externaltoolsdialog.cpp" line="+21"/>
        <location line="+130"/>
        <source>External Tools</source>
        <translation>बाहरी प्रोग्राम</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>ChromaZ can run these programs, but does not include them: they are separate third-party software under their own licences.</source>
        <translation>ChromaZ इन प्रोग्रामों को चला सकता है, पर इनमें शामिल नहीं करता: ये तीसरे पक्ष के अलग प्रोग्राम हैं जिनके अपने लाइसेंस हैं।</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;home page&lt;/a&gt;&lt;/small&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;वेबसाइट&lt;/a&gt;&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Reset</source>
        <translation>रीसेट करें</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>ब्राउज़ करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder that contains %1</source>
        <translation>वह फ़ोल्डर चुनें जिसमें यह है: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the chosen folder and search the usual places again</source>
        <translation>चुना हुआ फ़ोल्डर भूल जाएँ और फिर से सामान्य जगहों पर खोजें</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the ChromaZ data folder. Or choose the folder that contains %1 with Browse.</source>
        <translation>ChromaZ-plugins परियोजना द्वारा बिना बदले स्रोत कोड से बनाया गया, ChromaZ के डेटा फ़ोल्डर में अनपैक होता है। या «ब्राउज़ करें» से वह फ़ोल्डर चुनें जिसमें %1 है।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>ChromaZ-plugins परियोजना द्वारा बिना बदले स्रोत कोड से बनाया गया। या Homebrew से इंस्टॉल करें: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>⬇ Download %1...</source>
        <translation>⬇ %1 डाउनलोड करें...</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Homebrew से इंस्टॉल करें: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>ChromaZ-plugins परियोजना द्वारा बिना बदले स्रोत कोड से बनाया गया। या पैकेज मैनेजर से इंस्टॉल करें: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>पैकेज मैनेजर से इंस्टॉल करें: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Download the %1 plugin for this system from the ChromaZ-plugins project and unpack it into
%2</source>
        <translation>इस सिस्टम के लिए %1 प्लगइन ChromaZ-plugins परियोजना से डाउनलोड करें और इसमें अनपैक करें:
%2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1 is needed for the selected alignment algorithm.&lt;/b&gt;</source>
        <translation>&lt;b&gt;चुने गए संरेखण एल्गोरिदम के लिए %1 चाहिए।&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Version %1: %2&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ संस्करण %1: %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unknown</source>
        <translation>अज्ञात</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Installed%1&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ इंस्टॉल है%1&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> — version %1</source>
        <translation> — संस्करण %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Not found&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#c62828&quot;&gt;✖ नहीं मिला&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 not found</source>
        <translation>%1 नहीं मिला</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Folder with %1</source>
        <translation>%1 वाला फ़ोल्डर</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 not found in %2.</source>
        <translation>%2 में %1 नहीं मिला।</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Download %1</source>
        <translation>%1 डाउनलोड करें</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Download</source>
        <translation>डाउनलोड करें</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Downloading %1…</source>
        <translation>%1 डाउनलोड हो रहा है…</translation>
    </message>
    <message>
        <location line="-66"/>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Cancelling…</source>
        <translation>रद्द हो रहा है…</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Looking for the latest %1 plugin…</source>
        <translation>नवीनतम %1 प्लगइन खोजा जा रहा है…</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Download %1 %2 (%3 MB)?</source>
        <translation>%1 %2 (%3 MB) डाउनलोड करें?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From
%1

%2 is third-party software, not part of ChromaZ, licensed under %3. This build was made by the ChromaZ-plugins project from the unmodified sources, which are published in the same release. It will be put into
%4</source>
        <translation>स्रोत:
%1

%2 तीसरे पक्ष का सॉफ़्टवेयर है, ChromaZ का हिस्सा नहीं, लाइसेंस %3। यह बिल्ड ChromaZ-plugins परियोजना ने बिना बदले स्रोत कोड से बनाया है, जो उसी रिलीज़ में प्रकाशित है। इसे यहाँ रखा जाएगा:
%4</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>%1 %2 is installed in
%3</source>
        <translation>%1 %2 यहाँ इंस्टॉल है:
%3</translation>
    </message>
</context>
<context>
    <name>GelWidget</name>
    <message>
        <location filename="../virtualgel.cpp" line="+72"/>
        <source>Ladder</source>
        <translation>लैडर</translation>
    </message>
</context>
<context>
    <name>LabCalcDialog</name>
    <message>
        <location filename="../labcalcdialog.cpp" line="+80"/>
        <source>Lab Calculators</source>
        <translation>प्रयोगशाला कैलकुलेटर</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Sequence (optional): without it the mass is estimated from the length</source>
        <translation>अनुक्रम (वैकल्पिक): इसके बिना द्रव्यमान लंबाई से अनुमानित होता है</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sequence:</source>
        <translation>अनुक्रम:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Used when no sequence is entered</source>
        <translation>जब कोई अनुक्रम दर्ज न हो तब उपयोग होता है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Length:</source>
        <translation>लंबाई:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Single-stranded DNA</source>
        <translation>एकल-स्ट्रैंड DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Double-stranded DNA</source>
        <translation>दोहरा-स्ट्रैंड DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Single-stranded RNA</source>
        <translation>एकल-स्ट्रैंड RNA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecule:</source>
        <translation>अणु:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH (कृत्रिम ओलिगो)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-फ़ॉस्फ़ेट</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-ट्राइफ़ॉस्फ़ेट (ट्रांसक्राइब्ड RNA)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only with a sequence; the estimate from the length assumes 5&apos;-phosphates</source>
        <translation>केवल अनुक्रम के साथ; लंबाई से अनुमान 5&apos;-फ़ॉस्फ़ेट मानता है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5&apos; end:</source>
        <translation>5&apos; सिरा:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ε260 by base composition (single strands)</source>
        <translation>बेस संरचना से ε260 (एकल स्ट्रैंड)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>38 µg per OD (ssDNA; Cavaluzzi &amp; Borer 2004)</source>
        <translation>प्रति OD 38 µg (ssDNA; Cavaluzzi &amp; Borer 2004)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)</source>
        <translation>औसत: प्रति OD 50 / 33 / 40 µg (dsDNA / ssDNA / RNA)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ε260 from the spec sheet</source>
        <translation>विनिर्देश पत्र से ε260</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ε260 from the oligonucleotide&apos;s spec sheet (nearest-neighbour values are not calculated here)</source>
        <translation>ओलिगोन्यूक्लियोटाइड के विनिर्देश पत्र से ε260 (निकटतम-पड़ोसी मान यहाँ गणना नहीं होते)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ε260 from the spec sheet:</source>
        <translation>विनिर्देश पत्र से ε260:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>copies</source>
        <translation>प्रतियाँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert:</source>
        <translation>बदलें:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with 7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.</source>
        <translation>द्रव्यमान: न्यूक्लियोसाइड मोनोफ़ॉस्फ़ेट के औसत द्रव्यमान (Biopython और Thermo Fisher तालिका «DNA and RNA Molecular Weights and Conversions» की तरह): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-ट्राइफ़ॉस्फ़ेट: + 2·79.9799; दोहरा स्ट्रैंड = दोनों स्ट्रैंड; अस्पष्ट बेस — औसत। लंबाई से: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02। संरचना से ε260 (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA में 7.2·C और 9.9·U। 1 OD = 10⁶/ε nmol; प्रतियाँ = ng·10⁻⁹·6.02214076·10²³ / M।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Amount &amp;&amp; Copies</source>
        <translation>मात्रा और प्रतियाँ</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Insert : vector molar ratio</source>
        <translation>इंसर्ट : वेक्टर मोलर अनुपात</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+30"/>
        <source>Vector:</source>
        <translation>वेक्टर:</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Vector length:</source>
        <translation>वेक्टर लंबाई:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Insert length:</source>
        <translation>इंसर्ट लंबाई:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+28"/>
        <source>Insert : vector:</source>
        <translation>इंसर्ट : वेक्टर:</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>ng insert = ng vector · (insert length / vector length) · (insert : vector). Use the amounts recommended for your ligase kit.</source>
        <translation>इंसर्ट ng = वेक्टर ng · (इंसर्ट लंबाई / वेक्टर लंबाई) · (इंसर्ट : वेक्टर)। अपनी लाइगेज़ किट की अनुशंसित मात्राएँ इस्तेमाल करें।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ligation</source>
        <translation>लाइगेशन</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fragment</source>
        <translation>खंड</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (bp)</source>
        <translation>लंबाई (bp)</translation>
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
        <translation>वेक्टर</translation>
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
        <translation>आयतन (µl)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add Fragment</source>
        <translation>खंड जोड़ें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>हटाएँ</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the ratio. The defaults are editable numbers, not the recommendations of a particular kit.</source>
        <translation>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); हर इंसर्ट को वेक्टर मात्रा × अनुपात मिलता है। डिफ़ॉल्ट मान बदले जा सकने वाले अंक हैं, किसी किट की अनुशंसा नहीं।</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+395"/>
        <source>Insert %1</source>
        <translation>इंसर्ट %1</translation>
    </message>
    <message>
        <location line="-388"/>
        <source>Assembly</source>
        <translation>असेंबली</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>dsDNA (50 µg/ml per A260)</source>
        <translation>dsDNA (प्रति A260 50 µg/ml)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>RNA (40)</source>
        <translation>RNA (40)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ssDNA (33)</source>
        <translation>ssDNA (33)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>अन्य</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33</source>
        <translation>Thermo Fisher संदर्भ तालिका ssDNA के लिए 37 देती है; NanoDrop सॉफ़्टवेयर 33 इस्तेमाल करता है</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Dilution factor:</source>
        <translation>तनुकरण गुणक:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nucleic acid:</source>
        <translation>न्यूक्लिक अम्ल:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Factor:</source>
        <translation>गुणक:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, ≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.</source>
        <translation>सांद्रता = A260 · गुणक · तनुकरण (1 cm पथ)। शुद्धता: 260/280 ≈ 1.8 — शुद्ध DNA, ≈ 2.0 — RNA; 260/230 आमतौर पर 2.0–2.2।</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Absorbance</source>
        <translation>अवशोषण</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>C1 (stock)</source>
        <translation>C1 (स्टॉक)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V1 (stock volume)</source>
        <translation>V1 (स्टॉक आयतन)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>C2 (final)</source>
        <translation>C2 (अंतिम)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V2 (final volume)</source>
        <translation>V2 (अंतिम आयतन)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Calculate:</source>
        <translation>गणना करें:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.</source>
        <translation>C1·V1 = C2·V2: C1 और C2 एक ही इकाई में, V1 और V2 एक ही इकाई में।</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Concentration:</source>
        <translation>सांद्रता:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume:</source>
        <translation>आयतन:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight:</source>
        <translation>आणविक भार:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).</source>
        <translation>तौलने का द्रव्यमान: g = M (mol/l) · V (l) · MW (g/mol)।</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dilution &amp;&amp; Molarity</source>
        <translation>तनुकरण और मोलरता</translation>
    </message>
    <message>
        <location line="+7"/>
        <source> cells/ml per OD</source>
        <translation> कोशिकाएँ/ml प्रति OD</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cells per OD600:</source>
        <translation>प्रति OD600 कोशिकाएँ:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E. coli: about 8·10⁸ cells/ml at OD600 = 1. The factor is approximate and depends on the spectrophotometer and the strain: calibrate it with plate counts.</source>
        <translation>E. coli: OD600 = 1 पर लगभग 8·10⁸ कोशिकाएँ/ml। गुणक अनुमानित है और स्पेक्ट्रोफ़ोटोमीटर व स्ट्रेन पर निर्भर करता है: इसे प्लेट गणना से कैलिब्रेट करें।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>📋 Copy Results</source>
        <translation>📋 परिणाम कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the results of this tab as tab-separated text</source>
        <translation>इस टैब के परिणाम टैब से अलग किए गए पाठ के रूप में कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>बंद करें</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The sequence has characters that are not IUPAC nucleotide codes.</source>
        <translation>अनुक्रम में ऐसे अक्षर हैं जो IUPAC न्यूक्लियोटाइड कोड नहीं हैं।</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length (from the sequence)</source>
        <translation>लंबाई (अनुक्रम से)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>लंबाई</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight</source>
        <translation>आणविक भार</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> (estimate)</source>
        <translation> (अनुमान)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ε260 by composition needs the sequence of a single strand; choose another OD260 method.</source>
        <translation>संरचना से ε260 के लिए एकल स्ट्रैंड का अनुक्रम चाहिए; OD260 की कोई दूसरी विधि चुनें।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>38 µg per OD applies to single-stranded DNA.</source>
        <translation>प्रति OD 38 µg एकल-स्ट्रैंड DNA पर लागू होता है।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter ε260 from the spec sheet.</source>
        <translation>विनिर्देश पत्र से ε260 दर्ज करें।</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>For 100 µM, per OD260</source>
        <translation>100 µM के लिए, प्रति OD260</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Mass</source>
        <translation>द्रव्यमान</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Amount</source>
        <translation>मात्रा</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copies (molecules)</source>
        <translation>प्रतियाँ (अणु)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Insert needed</source>
        <translation>आवश्यक इंसर्ट</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vector : insert by mass</source>
        <translation>वेक्टर : इंसर्ट (द्रव्यमान से)</translation>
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
        <translation>%2 µl में %1 pmol</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Total</source>
        <translation>कुल</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark exactly one fragment as the vector.</source>
        <translation>ठीक एक खंड को वेक्टर के रूप में चिह्नित करें।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Concentration</source>
        <translation>सांद्रता</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (≈ 1.8 pure DNA, ≈ 2.0 RNA)</source>
        <translation>  (≈ 1.8 शुद्ध DNA, ≈ 2.0 RNA)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (usually 2.0–2.2)</source>
        <translation>  (आमतौर पर 2.0–2.2)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fill in the other three values (the divisor must not be 0).</source>
        <translation>बाकी तीन मान भरें (भाजक 0 नहीं होना चाहिए)।</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Weigh</source>
        <translation>तौलें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cells</source>
        <translation>कोशिकाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> per ml</source>
        <translation> प्रति ml</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../alignjob.cpp" line="-585"/>
        <location filename="../mainwindow.cpp" line="+79"/>
        <source>Overlap (CAP3-style)</source>
        <translation>ओवरलैप (CAP3 जैसा)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Gotoh (Affine)</source>
        <translation>Gotoh (एफ़ाइन)</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../mainwindow.cpp" line="+3"/>
        <source>Seed &amp; Extend (BLAST-like)</source>
        <translation>सीड और विस्तार (BLAST जैसा)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Banded DP</source>
        <translation>बैंडेड DP</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../mainwindow.cpp" line="+2"/>
        <source>Clustal-style</source>
        <translation>Clustal जैसा</translation>
    </message>
    <message>
        <location filename="../mainwindow.cpp" line="-7"/>
        <source>Overlap (CAP3-style, Sanger default)</source>
        <translation>ओवरलैप (CAP3 जैसा, Sanger के लिए डिफ़ॉल्ट)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Affine-Gap Block (Gotoh)</source>
        <translation>एफ़ाइन-गैप ब्लॉक (Gotoh)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needleman-Wunsch (Global)</source>
        <translation>Needleman-Wunsch (ग्लोबल)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Needleman-Wunsch</source>
        <translation>Needleman-Wunsch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smith-Waterman (Local)</source>
        <translation>Smith-Waterman (लोकल)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Smith-Waterman</source>
        <translation>Smith-Waterman</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Seed &amp;&amp; Extend (BLAST-like)</source>
        <translation>सीड और विस्तार (BLAST जैसा)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Banded DP (Global)</source>
        <translation>बैंडेड DP (ग्लोबल)</translation>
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
        <translation>अंतर्निहित, Clustal जैसा</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>Bowtie 2 (reference)</source>
        <translation>Bowtie 2 (संदर्भ पर)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>minimap2 (reference)</source>
        <translation>minimap2 (संदर्भ पर)</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>from %1</source>
        <translation>%1 से</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+1624"/>
        <source>ChromaZ — Sanger Alignment &amp; Contig Editor</source>
        <translation>ChromaZ — Sanger संरेखण और कॉन्टिग संपादक</translation>
    </message>
    <message>
        <location line="-1594"/>
        <source>Match %1 of %2</source>
        <translation>%2 में से मिलान %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>कोई मिलान नहीं</translation>
    </message>
    <message>
        <location line="+38"/>
        <location line="+1740"/>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <location line="-1733"/>
        <source>Aligning…</source>
        <translation>संरेखण हो रहा है…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment cancelled</source>
        <translation>संरेखण रद्द हुआ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> · alignment cancelled</source>
        <translation> · संरेखण रद्द हुआ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · alignment complete</source>
        <translation> · संरेखण पूरा हुआ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment complete</source>
        <translation>संरेखण पूरा हुआ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Alignment complete: </source>
        <translation>संरेखण पूरा हुआ: </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Alignment failed</source>
        <translation>संरेखण विफल रहा</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment</source>
        <translation>संरेखण</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Session autosaved</source>
        <translation>सत्र अपने आप सहेजा गया</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Autosave failed: </source>
        <translation>स्वतः सहेजना विफल रहा: </translation>
    </message>
    <message>
        <location line="+282"/>
        <source>📂 Open Sequencing Files...</source>
        <translation>📂 फ़ाइलें खोलें...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Load Reference Sequence...</source>
        <translation>🎯 संदर्भ लोड करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT</source>
        <translation>FASTA/GenBank/SnapGene/TXT से अपना संदर्भ अनुक्रम सेट करें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🗑 Clear Workspace</source>
        <translation>🗑 सब साफ़ करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all loaded tracks and sequences, reset workspace</source>
        <translation>सभी लोड किए गए ट्रैक और अनुक्रम हटाएँ, कार्यक्षेत्र रीसेट करें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📁 Open Project (.ChromaZ)...</source>
        <translation>📁 प्रोजेक्ट खोलें (.ChromaZ)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project (.ChromaZ)</source>
        <translation>💾 प्रोजेक्ट सहेजें (.ChromaZ)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Consensus FASTA...</source>
        <translation>📄 कंसेंसस FASTA निर्यात करें...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export Consensus FASTA</source>
        <translation>कंसेंसस FASTA निर्यात करें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export FASTA</source>
        <translation>FASTA निर्यात</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1675"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>कुछ निर्यात नहीं हुआ: कंसेंसस अनुक्रम नहीं है या फ़ाइल नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="-1672"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 एनोटेशन सहित GenBank निर्यात करें (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖼 Export View PNG...</source>
        <translation>🖼 दृश्य PNG निर्यात करें...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View Image</source>
        <translation>दृश्य छवि निर्यात करें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View PNG</source>
        <translation>दृश्य PNG निर्यात करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The view could not be exported (the image may be too large — zoom out and try again):
</source>
        <translation>दृश्य निर्यात नहीं हो सका (छवि शायद बहुत बड़ी है — ज़ूम घटाएँ और फिर कोशिश करें):
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧬 Export Aligned Reads (gapped FASTA)...</source>
        <translation>🧬 संरेखित रीड निर्यात करें (गैप सहित FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTA)...</source>
        <translation>📄 रीड निर्यात करें (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTQ)...</source>
        <translation>📄 रीड निर्यात करें (FASTQ)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Consensus (FASTQ)...</source>
        <translation>📄 कंसेंसस निर्यात करें (FASTQ)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The consensus without gaps, with the quality of each base (quality-weighted consensus)</source>
        <translation>गैप के बिना कंसेंसस, हर बेस की गुणवत्ता के साथ (गुणवत्ता-भारित कंसेंसस)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📈 Export Edited Trace (SCF)...</source>
        <translation>📈 संपादित क्रोमैटोग्राम निर्यात करें (SCF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected read (or all reads into a folder) as SCF v3 with the edits and trimming</source>
        <translation>चुना हुआ रीड (या सभी रीड एक फ़ोल्डर में) संपादनों और ट्रिमिंग सहित SCF v3 के रूप में</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 चयन को PDF में निर्यात करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected columns (or the whole alignment) as a vector PDF</source>
        <translation>चुने हुए कॉलम (या पूरा संरेखण) वेक्टर PDF के रूप में</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 चयन को PNG (300 dpi) में निर्यात करें...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF रिपोर्ट / प्रिंट...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>❌ Exit</source>
        <translation>❌ बाहर निकलें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↩ Undo</source>
        <translation>↩ पूर्ववत करें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>↪ Redo</source>
        <translation>↪ फिर से करें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📋 Copy Sequence</source>
        <translation>📋 अनुक्रम कॉपी करें</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>▭ Select Whole Sequence</source>
        <translation>▭ पूरा अनुक्रम चुनें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select the whole read, consensus or reference with the selection (without a selection, the consensus)</source>
        <translation>चयन वाला पूरा रीड, कंसेंसस या संदर्भ चुनें (चयन न हो तो कंसेंसस)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 चयन को छवि के रूप में कॉपी करें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Find Sequence...</source>
        <translation>🔍 अनुक्रम खोजें...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>◀ Find</source>
        <translation>◀ खोजें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find previous occurrence</source>
        <translation>पिछली घटना खोजें</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match IUPAC codes</source>
        <translation>IUPAC कोड का मिलान करें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Codes such as R, Y or N in the query match the bases they stand for</source>
        <translation>खोज में R, Y या N जैसे कोड उन बेस से मेल खाते हैं जिन्हें वे दर्शाते हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein (translated)</source>
        <translation>प्रोटीन (अनूदित)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)</source>
        <translation>संदर्भ और कंसेंसस के छह फ़्रेम में अमीनो अम्ल अनुक्रम खोजें (X — कोई भी अमीनो अम्ल)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mismatches: %1</source>
        <translation>बेमेल: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>⤵ Go to...</source>
        <translation>⤵ जाएँ...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)</source>
        <translation>संदर्भ (या कंसेंसस) की किसी स्थिति, कॉलम (c1234) या एनोटेशन पर जाएँ (Ctrl+G)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔖 Bookmark</source>
        <translation>🔖 बुकमार्क</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)</source>
        <translation>चयन पर या कर्सर के नीचे वाले कॉलम पर बुकमार्क लगाएँ या हटाएँ (Ctrl+B)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📝 Edit Bookmark Note...</source>
        <translation>📝 बुकमार्क टिप्पणी संपादित करें...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next Bookmark</source>
        <translation>अगला बुकमार्क</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Previous Bookmark</source>
        <translation>पिछला बुकमार्क</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔖 Bookmarks Tab</source>
        <translation>🔖 «बुकमार्क» टैब</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find ▶</source>
        <translation>खोजें ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next occurrence</source>
        <translation>अगली घटना खोजें</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SNP ▶</source>
        <translation>SNP ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to next Single Nucleotide Polymorphism</source>
        <translation>अगले एकल न्यूक्लियोटाइड बहुरूपता पर जाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>◀ SNP</source>
        <translation>◀ SNP</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to previous Single Nucleotide Polymorphism</source>
        <translation>पिछले एकल न्यूक्लियोटाइड बहुरूपता पर जाएँ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔵 Point Heteroplasmy (Double Peaks)</source>
        <translation>🔵 बिंदु हेटरोप्लाज़्मी (दोहरे पीक)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🔵 Heteroplasmy</source>
        <translation>🔵 हेटरोप्लाज़्मी</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan (PHFinder method); the arrow opens settings and the report</source>
        <translation>क्रोमैटोग्राम में दोहरे पीक (बिंदु हेटरोप्लाज़्मी) खोजें और उन्हें सियान रंग से चिह्नित करें (PHFinder विधि); तीर सेटिंग्स और रिपोर्ट खोलता है</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Heteroplasmy: double peaks in %n column(s)</source>
        <translation>
            <numerusform>हेटरोप्लाज़्मी: %n कॉलम में दोहरे पीक</numerusform>
            <numerusform>हेटरोप्लाज़्मी: %n कॉलम में दोहरे पीक</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Heteroplasmy Settings...</source>
        <translation>⚙ हेटरोप्लाज़्मी सेटिंग्स...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Detection thresholds (MR, SR, AQ) and the reference region to analyse</source>
        <translation>पहचान सीमाएँ (MR, SR, AQ) और विश्लेषण के लिए संदर्भ क्षेत्र</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Heteroplasmy Report...</source>
        <translation>📋 हेटरोप्लाज़्मी रिपोर्ट...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Table of double peaks per read, with TSV export</source>
        <translation>हर रीड के दोहरे पीक की तालिका, TSV निर्यात सहित</translation>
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
        <translation>✂ गुणवत्ता से ट्रिम</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>⚙ Trim Settings...</source>
        <translation>⚙ ट्रिम सेटिंग्स...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How «Trim Low Quality» trims read ends; trimming of reads when loading</source>
        <translation>«गुणवत्ता से ट्रिम» रीड के सिरे कैसे ट्रिम करता है; लोड करते समय रीड की ट्रिमिंग</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Vector Primers</source>
        <translation>✂ प्राइमर ट्रिम करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends</source>
        <translation>प्राइमर लाइब्रेरी में दिखाए गए प्राइमर (M13, T7, SP6, pGEX…) रीड के सिरों से ट्रिम करें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍+ Bases</source>
        <translation>🔍+ चौड़ाई</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase nucleotide base width spacing</source>
        <translation>बेस की चौड़ाई बढ़ाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍- Bases</source>
        <translation>🔍- चौड़ाई</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease nucleotide base width spacing</source>
        <translation>बेस की चौड़ाई घटाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📈+ Peaks</source>
        <translation>📈+ पीक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase chromatogram peak height amplitude</source>
        <translation>क्रोमैटोग्राम पीक की ऊँचाई बढ़ाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📉- Peaks</source>
        <translation>📉- पीक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease chromatogram peak height amplitude</source>
        <translation>क्रोमैटोग्राम पीक की ऊँचाई घटाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕+ Row Height</source>
        <translation>↕+ पंक्तियाँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase the vertical row height of each track</source>
        <translation>हर ट्रैक की पंक्ति ऊँचाई बढ़ाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕- Row Height</source>
        <translation>↕- पंक्तियाँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease the vertical row height of each track</source>
        <translation>हर ट्रैक की पंक्ति ऊँचाई घटाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔄 Reset Zoom</source>
        <translation>🔄 ज़ूम रीसेट</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset peak height, row height, and horizontal spacing to defaults</source>
        <translation>पीक ऊँचाई, पंक्ति ऊँचाई और बेस चौड़ाई डिफ़ॉल्ट पर लौटाएँ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔤 Bases Only</source>
        <translation>🔤 केवल बेस</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide the chromatograms and show only the base letters; press again to show them</source>
        <translation>क्रोमैटोग्राम छिपाएँ और केवल बेस अक्षर दिखाएँ; फिर से दबाने पर वे दोबारा दिखेंगे</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>🏷 Features</source>
        <translation>🏷 एनोटेशन</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+1531"/>
        <source>📋 Differences</source>
        <translation>📋 अंतर</translation>
    </message>
    <message>
        <location line="-1529"/>
        <source>📋 Export Differences TSV...</source>
        <translation>📋 अंतर निर्यात करें (TSV)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+318"/>
        <location line="+1209"/>
        <source>🎯 Primers</source>
        <translation>🎯 प्राइमर</translation>
    </message>
    <message>
        <location line="-1524"/>
        <source>Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)</source>
        <translation>लाइब्रेरी प्राइमरों के बंधन स्थल दिखाएँ या छिपाएँ (संदर्भ पर, या उसके न होने पर कंसेंसस पर)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎯 Primers Tab</source>
        <translation>🎯 «प्राइमर» टैब</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📥 Import Primers FASTA...</source>
        <translation>📥 प्राइमर आयात करें (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm शर्तें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Salt and primer concentrations for the nearest-neighbor Tm</source>
        <translation>निकटतम-पड़ोसी Tm के लिए लवण और प्राइमर सांद्रता</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 प्राइमर डिज़ाइन करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design PCR or sequencing primers for the selection, or check library primers, with Primer3 (a separate program: Alignment → External Tools)</source>
        <translation>चयन के लिए PCR या अनुक्रमण प्राइमर डिज़ाइन करें, या लाइब्रेरी प्राइमर जाँचें — Primer3 से (एक अलग प्रोग्राम: संरेखण → बाहरी प्रोग्राम)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Sequencing Primers for Weak Regions...</source>
        <translation>🛠 कमज़ोर क्षेत्रों के प्राइमर...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design sequencing primers (Primer3) to cover the consensus regions read by fewer than 2 reads or with a mean quality below Q20</source>
        <translation>ऐसे अनुक्रमण प्राइमर (Primer3) डिज़ाइन करें जो कंसेंसस के उन क्षेत्रों को ढकें जिन्हें 2 से कम रीड ने पढ़ा या जिनकी औसत गुणवत्ता Q20 से कम है</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧮 Calculators</source>
        <translation>🧮 कैलकुलेटर</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600 (the selected sequence is filled in)</source>
        <translation>प्रयोगशाला कैलकुलेटर: न्यूक्लिक अम्ल की मात्रा और प्रतियाँ, लाइगेशन, असेंबली, अवशोषण, तनुकरण और मोलरता, OD600 (चुना हुआ अनुक्रम भर दिया जाता है)</translation>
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
        <translation>संदर्भ और कंसेंसस के ORF तीर दिखाएँ या छिपाएँ (अक्षर पंक्तियाँ ORF A और ORF B बनी रहती हैं)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>➡ ORF Arrows (Ref)</source>
        <translation>➡ ORF तीर (संदर्भ)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>➡ ORF Arrows (Cons)</source>
        <translation>➡ ORF तीर (कंसेंसस)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+1498"/>
        <source>🌳 Tree</source>
        <translation>🌳 ट्री</translation>
    </message>
    <message>
        <location line="-1497"/>
        <source>Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel</source>
        <translation>विश्लेषण पैनल में कॉन्टिग रीड्स का फ़ाइलोजेनेटिक ट्री (Neighbor-Joining या UPGMA)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>➡ ORFs Tab</source>
        <translation>➡ «ORF» टैब</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Min ORF Length...</source>
        <translation>न्यूनतम ORF लंबाई...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Minimum ORF Length</source>
        <translation>न्यूनतम ORF लंबाई</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shortest ORF to list and draw (amino acids):</source>
        <translation>सूची और चित्र में सबसे छोटा ORF (अमीनो अम्ल):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF A (Ref)</source>
        <translation>ORF A (संदर्भ)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF B (Cons)</source>
        <translation>ORF B (कंसेंसस)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✂ Restriction Sites</source>
        <translation>✂ प्रतिबंध स्थल</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>⚙ Select Enzymes...</source>
        <translation>⚙ एंजाइम चुनें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose which restriction enzymes to show or hide</source>
        <translation>चुनें कि कौन-से प्रतिबंध एंजाइम दिखें या छिपें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>IUPAC Ambiguity</source>
        <translation>IUPAC कोड</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Quality-weighted</source>
        <translation>गुणवत्ता-भारित</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read bases vote with their Phred quality; close calls become N (like CAP3)</source>
        <translation>रीड के बेस अपनी Phred गुणवत्ता से मत देते हैं; करीबी मामले N बन जाते हैं (CAP3 की तरह)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Majority</source>
        <translation>बहुमत</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Each read base is one vote</source>
        <translation>हर रीड बेस एक मत है</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🔄 Auto RC</source>
        <translation>🔄 ऑटो-RC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically orient complementary reads to match reference strand</source>
        <translation>पूरक रीड को संदर्भ स्ट्रैंड के अनुसार अपने आप घुमाएँ</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>✖ Remove Reference (Auto Contig)</source>
        <translation>✖ संदर्भ हटाएँ (स्वचालित कॉन्टिग)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✖ Remove Reference</source>
        <translation>✖ संदर्भ हटाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧩 Split into Contigs</source>
        <translation>🧩 कॉन्टिग में बाँटें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧩 Split</source>
        <translation>🧩 बाँटें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧰 External Tools...</source>
        <translation>🧰 बाहरी प्रोग्राम...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧰 External Tools</source>
        <comment>toolbar: shorter if needed</comment>
        <translation>🧰 बाहरी प्रोग्राम</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bowtie 2, minimap2 and Primer3: status, location and how to install them</source>
        <translation>Bowtie 2, minimap2 और Primer3: स्थिति, स्थान और इंस्टॉल करने का तरीका</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>🌐 BLASTn</source>
        <translation>🌐 BLASTn</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send selected region to NCBI BLASTn in web browser</source>
        <translation>चुना हुआ क्षेत्र वेब ब्राउज़र में NCBI BLASTn पर भेजें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📊 Properties</source>
        <translation>📊 गुण</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity</source>
        <translation>GC प्रोफ़ाइल, अनुमानित Tm, आणविक भार और काइट-डूलिटल जलविरागिता दिखाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔊 Read Aloud</source>
        <translation>🔊 पढ़कर सुनाएँ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔇 Stop</source>
        <translation>🔇 रोकें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project As...</source>
        <translation>💾 प्रोजेक्ट इस रूप में सहेजें...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 वर्चुअल जेल...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Simulate an agarose gel of the consensus digested with the selected restriction enzymes</source>
        <translation>चुने हुए प्रतिबंध एंजाइमों से काटे गए कंसेंसस का एगरोज़ जेल सिम्युलेट करें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⌨ Command-line options...</source>
        <translation>⌨ कमांड-लाइन विकल्प...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ℹ About ChromaZ...</source>
        <translation>ℹ ChromaZ के बारे में...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Qt...</source>
        <translation>Qt के बारे में...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;File</source>
        <translation>फ़ाइल(&amp;F)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🕘 Open Recent</source>
        <translation>🕘 हाल की फ़ाइलें</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+220"/>
        <source>📤 Export</source>
        <translation>📤 निर्यात</translation>
    </message>
    <message>
        <location line="-201"/>
        <source>&amp;Edit</source>
        <translation>संपादन(&amp;E)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>🔧 Search Options</source>
        <translation>🔧 खोज विकल्प</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;View</source>
        <translation>दृश्य(&amp;V)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>☰ Header Rows</source>
        <translation>☰ हेडर पंक्तियाँ</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;Alignment</source>
        <translation>संरेखण(&amp;A)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧬 Algorithm</source>
        <translation>🧬 एल्गोरिदम</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚙ minimap2 Preset</source>
        <translation>⚙ minimap2 प्रीसेट</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚖ Consensus</source>
        <translation>⚖ कंसेंसस</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Analysis</source>
        <translation>विश्लेषण(&amp;N)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>&amp;Speech</source>
        <translation>वाणी(&amp;S)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎙 Select Voice</source>
        <translation>🎙 आवाज़ चुनें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⏱ Speed Presets</source>
        <translation>⏱ गति</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (बहुत धीमी)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x (धीमी)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x (सामान्य)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x (तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x (और तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (बहुत तेज़)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (दोगुनी)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&amp;Help</source>
        <translation>सहायता(&amp;H)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>🌐 Language</source>
        <translation>🌐 भाषा</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System default (%1)</source>
        <translation>सिस्टम डिफ़ॉल्ट (%1)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language</source>
        <translation>भाषा</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The new language of the interface is used after ChromaZ is restarted.</source>
        <translation>इंटरफ़ेस की नई भाषा ChromaZ को फिर से शुरू करने के बाद लागू होगी।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>File &amp; Project</source>
        <translation>फ़ाइल और प्रोजेक्ट</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Export the consensus, the alignment, the reads, traces, images and tables</source>
        <translation>कंसेंसस, संरेखण, रीड, क्रोमैटोग्राम, छवियाँ और तालिकाएँ निर्यात करें</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language of the interface (the new language is used after a restart)</source>
        <translation>इंटरफ़ेस की भाषा (नई भाषा फिर से शुरू करने के बाद लागू होती है)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment &amp; Assembly</source>
        <translation>संरेखण और असेंबली</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Algo: </source>
        <translation> एल्गोरिदम: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select pairwise alignment algorithm</source>
        <translation>युग्मित संरेखण एल्गोरिदम चुनें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Preset: </source>
        <translation> प्रीसेट: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads</source>
        <translation>minimap2 प्रीसेट (-x): map-ont Sanger और Nanopore दोनों रीड के लिए उपयुक्त है</translation>
    </message>
    <message>
        <location line="+17"/>
        <source> Min Id%: </source>
        <translation> न्यून. Id%: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum identity threshold to include read into contig</source>
        <translation>रीड को कॉन्टिग में शामिल करने की न्यूनतम समानता</translation>
    </message>
    <message>
        <location line="+16"/>
        <source> Code: </source>
        <translation> कोड: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Genetic Code Translation Table</source>
        <translation>अनुवाद के लिए आनुवंशिक कोड तालिका</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Standard</source>
        <translation>मानक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vertebrate Mito</source>
        <translation>कशेरुकी माइटो</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bacterial/Plastid</source>
        <translation>जीवाणु/लवक</translation>
    </message>
    <message>
        <location line="+9"/>
        <source> Refine: </source>
        <translation> चक्र: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)</source>
        <translation>कंसेंसस सुधार चक्र: सभी रीड को पिछले चक्र के कंसेंसस पर फिर से संरेखित करें (0 = बंद)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source> Threads: </source>
        <translation> थ्रेड: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>auto</source>
        <translation>स्वचालित</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Worker threads for read alignment (auto = number of CPU cores)</source>
        <translation>रीड संरेखण के लिए वर्कर थ्रेड (auto = CPU कोर की संख्या)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>View &amp; Zoom</source>
        <translation>दृश्य और ज़ूम</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Edit &amp; Navigation</source>
        <translation>संपादन और नेविगेशन</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+807"/>
        <source>Find bases...</source>
        <translation>बेस खोजें...</translation>
    </message>
    <message>
        <location line="-796"/>
        <source>Search options: IUPAC codes, mismatches, protein</source>
        <translation>खोज विकल्प: IUPAC कोड, बेमेल, प्रोटीन</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Analysis &amp; Tools</source>
        <translation>विश्लेषण और टूल</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Results &amp; Annotations</source>
        <translation>परिणाम और एनोटेशन</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Text-to-Speech Controls</source>
        <translation>पढ़कर सुनाने के नियंत्रण</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Load Reference Sequence</source>
        <translation>संदर्भ अनुक्रम लोड करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Text (*.txt);;All Files (*)</source>
        <translation>अनुक्रम फ़ाइलें (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;पाठ (*.txt);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+5"/>
        <source>Load Reference</source>
        <translation>संदर्भ लोड करें</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not extract a valid sequence from the selected file.</source>
        <translation>चुनी हुई फ़ाइल से मान्य अनुक्रम नहीं निकाला जा सका।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not read the reference file:
</source>
        <translation>संदर्भ फ़ाइल पढ़ी नहीं जा सकी:
</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The reference is %1 bp long; ChromaZ supports references up to %2 bp.</source>
        <translation>संदर्भ %1 bp लंबा है; ChromaZ %2 bp तक के संदर्भ का समर्थन करता है।</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Reference loaded: %1 (%2 bp%3%4%5)</source>
        <translation>संदर्भ लोड हुआ: %1 (%2 bp%3%4%5)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, circular</source>
        <translation>, वृत्ताकार</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, %1 features</source>
        <translation>, %1 एनोटेशन</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>, %n primer(s) added to the library</source>
        <translation>
            <numerusform>, %n प्राइमर लाइब्रेरी में जोड़ा गया</numerusform>
            <numerusform>, %n प्राइमर लाइब्रेरी में जोड़े गए</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear Workspace</source>
        <translation>कार्यक्षेत्र साफ़ करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Are you sure you want to remove all loaded tracks and reset the alignment view?</source>
        <translation>क्या आप सभी लोड किए गए ट्रैक हटाकर संरेखण दृश्य रीसेट करना चाहते हैं?</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>About ChromaZ</source>
        <translation>ChromaZ के बारे में</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger Chromatogram Alignment &amp; Contig Editor&lt;/b&gt;&lt;/p&gt;&lt;p&gt;High-performance cross-platform application for Sanger trace inspection, contig assembly, restriction mapping, and sequence analysis.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Author:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Released under the MIT License.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Built with &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, see Help → About Qt).&lt;/p&gt;&lt;p&gt;Restriction enzyme data: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, a free and independent resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs that ChromaZ only runs; they are not part of ChromaZ.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger क्रोमैटोग्राम संरेखण और कॉन्टिग संपादक&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Sanger क्रोमैटोग्राम जाँचने, कॉन्टिग असेंबल करने, प्रतिबंध मानचित्रण और अनुक्रम विश्लेषण के लिए उच्च प्रदर्शन वाला क्रॉस-प्लेटफ़ॉर्म ऐप्लिकेशन।&lt;/p&gt;&lt;p&gt;&lt;b&gt;लेखक:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;MIT लाइसेंस के तहत जारी।&lt;/p&gt;&lt;hr&gt;&lt;p&gt;&lt;b&gt;Qt %2&lt;/b&gt; से बनाया गया (LGPL-3.0, देखें सहायता → Qt के बारे में)।&lt;/p&gt;&lt;p&gt;प्रतिबंध एंजाइम डेटा: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, एक मुफ़्त और स्वतंत्र संसाधन; REBASE डेटा के लिए कोई शुल्क नहीं लिया जाता (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;)।&lt;/p&gt;&lt;p&gt;बिंदु हेटरोप्लाज़्मी: PHFinder की विधि (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;)।&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) और Primer3 (GPL-2.0-or-later) अलग प्रोग्राम हैं जिन्हें ChromaZ केवल चलाता है; वे ChromaZ का हिस्सा नहीं हैं।&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Third-Party Licenses...</source>
        <translation>तीसरे पक्ष के लाइसेंस...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The third-party notices could not be read.</source>
        <translation>तीसरे पक्ष की सूचनाएँ पढ़ी नहीं जा सकीं।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Third-Party Licenses</source>
        <translation>तीसरे पक्ष के लाइसेंस</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open Sequencing / Alignment Files</source>
        <translation>अनुक्रमण / संरेखण फ़ाइलें खोलें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)</source>
        <translation>सभी समर्थित फ़ाइलें (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;पाठ (*.txt);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>%1 (unsupported format)</source>
        <translation>%1 (असमर्थित फ़ॉर्मेट)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Files</source>
        <translation>फ़ाइलें खोलें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not load:
%1</source>
        <translation>लोड नहीं हो सका:
%1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Project</source>
        <translation>प्रोजेक्ट खोलें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:
%1</source>
        <translation>प्रोजेक्ट लोड नहीं हो सका। फ़ाइल अपठनीय, दूषित या ChromaZ प्रोजेक्ट नहीं हो सकती है:
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open ChromaZ Project</source>
        <translation>ChromaZ प्रोजेक्ट खोलें</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+24"/>
        <source>ChromaZ Project (*.ChromaZ)</source>
        <translation>ChromaZ प्रोजेक्ट (*.ChromaZ)</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Save Project</source>
        <translation>प्रोजेक्ट सहेजें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be saved to:
%1

%2</source>
        <translation>प्रोजेक्ट यहाँ सहेजा नहीं जा सका:
%1

%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save ChromaZ Project</source>
        <translation>ChromaZ प्रोजेक्ट सहेजें</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsaved changes</source>
        <translation>बिना सहेजे बदलाव</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The workspace has unsaved changes. Save the project before continuing?</source>
        <translation>कार्यक्षेत्र में बिना सहेजे बदलाव हैं। आगे बढ़ने से पहले प्रोजेक्ट सहेजें?</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Clear list</source>
        <translation>सूची साफ़ करें</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Recent</source>
        <translation>हाल की फ़ाइलें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file no longer exists:
%1</source>
        <translation>फ़ाइल अब मौजूद नहीं है:
%1</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+40"/>
        <location line="+3"/>
        <source>Restore session</source>
        <translation>सत्र पुनर्स्थापित करें</translation>
    </message>
    <message>
        <location line="-41"/>
        <source>An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).
Restore it?</source>
        <translation>%1 का अपने आप सहेजा गया सत्र मिला (ChromaZ शायद अचानक बंद हो गया था)।
इसे पुनर्स्थापित करें?</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).
Restore them?</source>
        <translation>
            <numerusform>%1 का %n विंडो का स्वतः सहेजा गया सत्र मिला (ChromaZ शायद अचानक बंद हो गया था)।
क्या इसे पुनर्स्थापित करें?</numerusform>
            <numerusform>%1 के %n विंडो के स्वतः सहेजे गए सत्र मिले (ChromaZ शायद अचानक बंद हो गया था)।
क्या इन्हें पुनर्स्थापित करें?</numerusform>
        </translation>
    </message>
    <message>
        <location line="+38"/>
        <source>The autosaved session could not be loaded. The file was kept as:
%1</source>
        <translation>अपने आप सहेजा गया सत्र लोड नहीं हो सका। फ़ाइल इस रूप में रखी गई:
%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The autosaved session could not be loaded. The file was left in place:
%1</source>
        <translation>अपने आप सहेजा गया सत्र लोड नहीं हो सका। फ़ाइल अपनी जगह छोड़ दी गई:
%1</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>Move the %n read(s) below the red line into new windows: they are assembled into contigs (Min Id%), one window per contig; reads that join no contig go to one more window</source>
        <translation>
            <numerusform>लाल रेखा के नीचे के %n रीड को नए विंडो में ले जाएँ: रीड कॉन्टिग में जोड़े जाते हैं (Min Id%), हर कॉन्टिग अपने विंडो में; जो रीड किसी कॉन्टिग में नहीं आते, वे एक और विंडो में</numerusform>
            <numerusform>लाल रेखा के नीचे के %n रीड को नए विंडो में ले जाएँ: रीड कॉन्टिग में जोड़े जाते हैं (Min Id%), हर कॉन्टिग अपने विंडो में; जो रीड किसी कॉन्टिग में नहीं आते, वे एक और विंडो में</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+35"/>
        <source>All reads are in the contig: nothing to split</source>
        <translation>सभी रीड कॉन्टिग में हैं: बाँटने को कुछ नहीं</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Wait until the alignment is finished</source>
        <translation>अलाइनमेंट पूरा होने तक प्रतीक्षा करें</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Assembling contigs from the reads below the line…</source>
        <translation>रेखा के नीचे के रीड से कॉन्टिग बनाए जा रहे हैं…</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+26"/>
        <source>Split into Contigs</source>
        <translation>कॉन्टिग में बाँटें</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Splitting cancelled</source>
        <translation>बाँटना रद्द किया गया</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The reads below the line form no contig at Min Id% = %1%</source>
        <translation>Min Id% = %1% पर रेखा के नीचे के रीड कोई कॉन्टिग नहीं बनाते</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Contig %1</source>
        <translation>कॉन्टिग %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unassembled reads</source>
        <translation>असंयोजित रीड</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n read(s) form no contig: moved to a new window</source>
        <translation>
            <numerusform>%n रीड कोई कॉन्टिग नहीं बनाता: नए विंडो में ले जाया गया</numerusform>
            <numerusform>%n रीड कोई कॉन्टिग नहीं बनाते: नए विंडो में ले जाए गए</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n new contig window(s)</source>
        <translation>
            <numerusform>%n नया कॉन्टिग विंडो</numerusform>
            <numerusform>%n नए कॉन्टिग विंडो</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n read(s) joined no contig</source>
        <translation>
            <numerusform>; %n रीड किसी कॉन्टिग में नहीं आया</numerusform>
            <numerusform>; %n रीड किसी कॉन्टिग में नहीं आए</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Show or hide the annotations (features) of the reference</source>
        <translation>संदर्भ के एनोटेशन दिखाएँ या छिपाएँ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features</source>
        <translation>संदर्भ में कोई एनोटेशन नहीं है: एनोटेशन देखने के लिए GenBank (.gb, .gbk) संदर्भ लोड करें</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Differences of the consensus from the reference (the arrow exports them as TSV)</source>
        <translation>संदर्भ से कंसेंसस के अंतर (तीर इन्हें TSV में निर्यात करता है)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to see differences</source>
        <translation>अंतर देखने के लिए संदर्भ अनुक्रम लोड करें</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+264"/>
        <source>No alignment</source>
        <translation>कोई संरेखण नहीं</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q&lt;20): %7</source>
        <translation>कॉलम: %1   |   ढके: %2 (%3%)   |   औसत गहराई: %4   |   अधिकतम गहराई: %5   |   गहराई ≥ 2: %6%   |   कॉलम Q&lt;20: %7</translation>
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
        <translation>कमज़ोर क्षेत्रों के अनुक्रमण प्राइमर</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>There is no consensus yet: open and align reads first.</source>
        <translation>अभी कोई कंसेंसस नहीं है: पहले रीड खोलें और संरेखित करें।</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Every consensus base is read by at least 2 reads with a mean quality of Q20 or more.</source>
        <translation>कंसेंसस के हर बेस को कम से कम 2 रीड ने Q20 या उससे अधिक औसत गुणवत्ता से पढ़ा है।</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>%n weak region(s) (%1 bp): press «Design» for sequencing primers</source>
        <translation>
            <numerusform>%n कमज़ोर क्षेत्र (%1 bp): अनुक्रमण प्राइमर के लिए «डिज़ाइन करें» दबाएँ</numerusform>
            <numerusform>%n कमज़ोर क्षेत्र (%1 bp): अनुक्रमण प्राइमर के लिए «डिज़ाइन करें» दबाएँ</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tm Conditions</source>
        <translation>Tm शर्तें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties».</source>
        <translation>लाइब्रेरी प्राइमरों और «गुण» में चयन का निकटतम-पड़ोसी Tm (SantaLucia 1998)।</translation>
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
        <translation>प्राइमर:</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Find protein...</source>
        <translation>प्रोटीन खोजें...</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+16"/>
        <source>Go to</source>
        <translation>जाएँ</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>position in the reference, c1234 or a feature name</source>
        <translation>संदर्भ में स्थिति, c1234 या एनोटेशन का नाम</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>position in the consensus or c1234 (column)</source>
        <translation>कंसेंसस में स्थिति या c1234 (कॉलम)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Go to:</source>
        <translation>यहाँ जाएँ:</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+1"/>
        <location line="+4"/>
        <location line="+1"/>
        <source>Export Aligned Reads</source>
        <translation>संरेखित रीड निर्यात करें</translation>
    </message>
    <message>
        <location line="-6"/>
        <location line="+11"/>
        <location line="+23"/>
        <source>There are no reads to export.</source>
        <translation>निर्यात के लिए कोई रीड नहीं है।</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Include the %1 reads excluded from the contig?</source>
        <translation>कॉन्टिग से बाहर रखे गए %1 रीड भी शामिल करें?</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>The file could not be written:
</source>
        <translation>फ़ाइल नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Aligned reads written: </source>
        <translation>संरेखित रीड लिखे गए: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <location line="+3"/>
        <location line="+5"/>
        <source>Export Reads</source>
        <translation>रीड निर्यात करें</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>As aligned (reverse reads reverse-complemented)</source>
        <translation>जैसे संरेखित हैं (रिवर्स रीड रिवर्स कॉम्प्लिमेंट में)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Original (as read)</source>
        <translation>मूल (जैसे पढ़े गए)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orientation of the reads:</source>
        <translation>रीड की दिशा:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reads written: </source>
        <translation>रीड लिखे गए: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <source>Export Consensus FASTQ</source>
        <translation>कंसेंसस FASTQ निर्यात करें</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+6"/>
        <source>Export Edited Trace</source>
        <translation>संपादित क्रोमैटोग्राम निर्यात करें</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Export Edited Trace (SCF)</source>
        <translation>संपादित क्रोमैटोग्राम निर्यात करें (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The read has no trace data, or the file could not be written:
</source>
        <translation>रीड में क्रोमैटोग्राम डेटा नहीं है, या फ़ाइल नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Folder for the edited traces of all reads (SCF)</source>
        <translation>सभी रीड के संपादित क्रोमैटोग्राम के लिए फ़ोल्डर (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 of %2 reads written as SCF to %3</source>
        <translation>%2 में से %1 रीड SCF के रूप में %3 में लिखे गए</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, त्रुटि सीमा %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>bases below Phred %1</source>
        <translation>Phred %1 से नीचे के बेस</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>; reads that would become shorter than %1 bases stay whole</source>
        <translation>; जो रीड %1 बेस से छोटे हो जाते, वे पूरे रहते हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the low-quality ends of all reads now (%1).
The arrow opens Trim Settings.</source>
        <translation>अभी सभी रीड के कम गुणवत्ता वाले सिरे ट्रिम करें (%1)।
तीर ट्रिम सेटिंग्स खोलता है।</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>⚖ Consensus: Majority</source>
        <translation>⚖ बहुमत से</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>⚖ Consensus: Quality</source>
        <translation>⚖ गुणवत्ता से</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: each read base is one vote (click to change)</source>
        <translation>कंसेंसस: हर रीड बेस एक मत है (बदलने के लिए क्लिक करें)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: read bases vote with their Phred quality (click to change)</source>
        <translation>कंसेंसस: रीड के बेस अपनी Phred गुणवत्ता से मत देते हैं (बदलने के लिए क्लिक करें)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Analysis Panel</source>
        <translation>विश्लेषण पैनल</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🗺 Coverage</source>
        <translation>🗺 कवरेज</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🛠 Design...</source>
        <translation>🛠 डिज़ाइन करें...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check with Primer3</source>
        <translation>🔍 Primer3 से जाँचें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tm, GC, self-dimers, hairpin and 3&apos; end stability by Primer3 for the primers selected in this table (all primers when no row is selected); they are ticked in the «Design Primers» window</source>
        <translation>इस तालिका में चुने गए प्राइमरों (कोई पंक्ति न चुनी हो तो सभी) के लिए Primer3 से Tm, GC, सेल्फ़-डाइमर, हेयरपिन और 3&apos; सिरे की स्थिरता; «प्राइमर डिज़ाइन करें» विंडो में वे टिक हो जाते हैं</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>🔖 Bookmarks</source>
        <translation>🔖 बुकमार्क</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>🗂 Analysis Panel</source>
        <translation>🗂 विश्लेषण पैनल</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show or hide the analysis panel at the bottom of the window</source>
        <translation>विंडो के नीचे विश्लेषण पैनल दिखाएँ या छिपाएँ</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Command-line options</source>
        <translation>कमांड-लाइन विकल्प</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>बंद करें</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Find Sequence</source>
        <translation>अनुक्रम खोजें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nucleotide query string:</source>
        <translation>खोजने के लिए न्यूक्लियोटाइड अनुक्रम:</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>minimap2 -x %1</source>
        <translation>minimap2 -x %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needs minimap2 2.%1 or later (installed: %2)</source>
        <translation>minimap2 2.%1 या नया चाहिए (इंस्टॉल है: %2)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Align the reads to the reference with %1 (external program)</source>
        <translation>%1 (बाहरी प्रोग्राम) से रीड को संदर्भ पर संरेखित करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to enable %1</source>
        <translation>%1 चालू करने के लिए संदर्भ अनुक्रम लोड करें</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Forget the loaded reference: build the contig from the reads again and re-align</source>
        <translation>लोड किया गया संदर्भ भूल जाएँ: रीड से फिर से कॉन्टिग बनाएँ और दोबारा संरेखित करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No reference is loaded: the contig is built from the reads</source>
        <translation>कोई संदर्भ लोड नहीं है: कॉन्टिग रीड से बनाया जाता है</translation>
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
        <translation>बड़ा रीड सेट</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; contains %2 reads (%3 bases). Loading all of them needs about %4 of memory and makes the alignment slow.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; में %2 रीड हैं (%3 बेस)। सभी को लोड करने के लिए लगभग %4 मेमोरी चाहिए और संरेखण धीमा हो जाएगा।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reads to load:</source>
        <translation>लोड करने के लिए रीड:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Load All</source>
        <translation>सभी लोड करें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A random sample (always the same for the same file), in the original order</source>
        <translation>यादृच्छिक नमूना (एक ही फ़ाइल के लिए हमेशा वही), मूल क्रम में</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The longest reads, in the original order</source>
        <translation>सबसे लंबे रीड, मूल क्रम में</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Random %1</source>
        <translation>यादृच्छिक %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Longest %1</source>
        <translation>सबसे लंबे %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Turn on 🔵 Heteroplasmy to find double peaks</source>
        <translation>दोहरे पीक खोजने के लिए 🔵 हेटरोप्लाज़्मी चालू करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks found with the current settings</source>
        <translation>मौजूदा सेटिंग्स से कोई दोहरा पीक नहीं मिला</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Jump to the next double peak (point heteroplasmy)</source>
        <translation>अगले दोहरे पीक पर जाएँ (बिंदु हेटरोप्लाज़्मी)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to the previous double peak (point heteroplasmy)</source>
        <translation>पिछले दोहरे पीक पर जाएँ (बिंदु हेटरोप्लाज़्मी)</translation>
    </message>
</context>
<context>
    <name>MiniMapWidget</name>
    <message>
        <location filename="../minimapwidget.cpp" line="+41"/>
        <source>No alignment</source>
        <translation>कोई संरेखण नहीं</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>max depth %1</source>
        <translation>अधिकतम गहराई %1</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>n/a</source>
        <translation>लागू नहीं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Column %1
Depth: %2
Mean Phred: %3</source>
        <translation>कॉलम %1
गहराई: %2
औसत Phred: %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
GC (50-bp window): %1 %</source>
        <translation>
GC (50-bp विंडो): %1 %</translation>
    </message>
</context>
<context>
    <name>Minimap2</name>
    <message>
        <location filename="../minimap2.cpp" line="+84"/>
        <source>lr:hq — accurate long reads (Q20+)</source>
        <translation>lr:hq — सटीक लंबे रीड (Q20+)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sr — short reads</source>
        <translation>sr — छोटे रीड</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>minimap2 was not found.</source>
        <translation>minimap2 नहीं मिला।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown minimap2 preset: %1</source>
        <translation>अज्ञात minimap2 प्रीसेट: %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not create a temporary folder for minimap2: %1</source>
        <translation>minimap2 के लिए अस्थायी फ़ोल्डर नहीं बन सका: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>minimap2: aligning reads</source>
        <translation>minimap2: रीड संरेखित किए जा रहे हैं</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>minimap2 did not write its result (%1).</source>
        <translation>minimap2 ने अपना परिणाम नहीं लिखा (%1)।</translation>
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
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cons</source>
        <translation>कंसेंसस</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Min length:</source>
        <translation>न्यूनतम लंबाई:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortest ORF to list and to draw (amino acids, without the stop codon)</source>
        <translation>सूची और चित्र में सबसे छोटा ORF (अमीनो अम्ल, स्टॉप कोडॉन के बिना)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Starts:</source>
        <translation> शुरुआत:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ATG + alternative</source>
        <translation>ATG + वैकल्पिक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop to stop</source>
        <translation>स्टॉप से स्टॉप तक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start codons: ATG; ATG and the alternative starts of the genetic code (toolbar «Code»); or any codon after a stop</source>
        <translation>स्टार्ट कोडॉन: ATG; ATG और आनुवंशिक कोड के वैकल्पिक स्टार्ट (टूलबार «कोड»); या स्टॉप के बाद कोई भी कोडॉन</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Protein</source>
        <translation>प्रोटीन कॉपी करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the protein of the selected ORF</source>
        <translation>चुने हुए ORF का प्रोटीन कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy DNA</source>
        <translation>DNA कॉपी करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the DNA of the selected ORF (5&apos;→3&apos; on its strand)</source>
        <translation>चुने हुए ORF का DNA कॉपी करें (उसके स्ट्रैंड पर 5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein Properties...</source>
        <translation>प्रोटीन गुण...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass, composition and hydrophobicity of the selected ORF protein</source>
        <translation>चुने हुए ORF के प्रोटीन का द्रव्यमान, संरचना और जलविरागिता</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export Proteins (FASTA)...</source>
        <translation>प्रोटीन निर्यात करें (FASTA)...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the proteins of all listed ORFs</source>
        <translation>सूची के सभी ORF के प्रोटीन सहेजें</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sequence</source>
        <translation>अनुक्रम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Frame</source>
        <translation>फ़्रेम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start</source>
        <translation>शुरुआत</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>End</source>
        <translation>अंत</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>स्ट्रैंड</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (aa)</source>
        <translation>लंबाई (aa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Partial</source>
        <translation>अधूरा</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass (kDa)</source>
        <translation>द्रव्यमान (kDa)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No stop codon before the end of the sequence</source>
        <translation>अनुक्रम के अंत से पहले कोई स्टॉप कोडॉन नहीं</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Reference</source>
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Contig</source>
        <translation>कॉन्टिग</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>कंसेंसस</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>partial</source>
        <translation>अधूरा</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>  %n ORF(s) on the reference, %1 on the consensus</source>
        <translation>
            <numerusform>  संदर्भ पर %n ORF, कंसेंसस पर %1</numerusform>
            <numerusform>  संदर्भ पर %n ORF, कंसेंसस पर %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>  %n ORF(s) on the consensus</source>
        <translation>
            <numerusform>  कंसेंसस पर %n ORF</numerusform>
            <numerusform>  कंसेंसस पर %n ORF</numerusform>
        </translation>
    </message>
    <message>
        <location line="+45"/>
        <location line="+2"/>
        <source>Export ORF Proteins</source>
        <translation>ORF प्रोटीन निर्यात करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>फ़ाइल नहीं लिखी जा सकी:
%1</translation>
    </message>
</context>
<context>
    <name>PhReportDialog</name>
    <message>
        <location filename="../heteroplasmydialogs.cpp" line="+27"/>
        <source>Double peak</source>
        <translation>दोहरा पीक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks</source>
        <translation>कोई दोहरा पीक नहीं</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skipped: mean quality %1 &lt; %2</source>
        <translation>छोड़ा गया: औसत गुणवत्ता %1 &lt; %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: no chromatogram</source>
        <translation>छोड़ा गया: क्रोमैटोग्राम नहीं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: the read does not cover the region</source>
        <translation>छोड़ा गया: रीड क्षेत्र को नहीं ढकता</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not aligned yet</source>
        <translation>छोड़ा गया: अभी संरेखित नहीं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not in the contig</source>
        <translation>छोड़ा गया: कॉन्टिग में नहीं</translation>
    </message>
    <message>
        <location line="+116"/>
        <source>Point Heteroplasmy Report</source>
        <translation>बिंदु हेटरोप्लाज़्मी रिपोर्ट</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track</source>
        <translation>ट्रैक</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>स्ट्रैंड</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref pos</source>
        <translation>संदर्भ स्थिति</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Column</source>
        <translation>कॉलम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Read base</source>
        <translation>रीड में स्थिति</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Called</source>
        <translation>पढ़ा गया</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main</source>
        <translation>मुख्य</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary</source>
        <translation>द्वितीयक</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ratio %</source>
        <translation>अनुपात %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main height</source>
        <translation>मुख्य ऊँचाई</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary height</source>
        <translation>द्वितीयक ऊँचाई</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>औसत Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>स्थिति</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Double-click a double peak to show it in the alignment</source>
        <translation>किसी दोहरे पीक को संरेखण में देखने के लिए उस पर डबल-क्लिक करें</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>💾 Export TSV...</source>
        <translation>💾 TSV निर्यात करें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>बंद करें</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n double peak(s)</source>
        <translation>
            <numerusform>%n दोहरा पीक</numerusform>
            <numerusform>%n दोहरे पीक</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source> in %1 of %n analysed read(s)</source>
        <translation>
            <numerusform> %n विश्लेषित रीड में से %1 में</numerusform>
            <numerusform> %n विश्लेषित रीड में से %1 में</numerusform>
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
        <translation>, क्षेत्र %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region from %1</source>
        <translation>, क्षेत्र %1 से</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region up to %1</source>
        <translation>, क्षेत्र %1 तक</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Highlighting in the alignment is off (🔵 Heteroplasmy).</source>
        <translation> संरेखण में हाइलाइट बंद है (🔵 हेटरोप्लाज़्मी)।</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+6"/>
        <source>Export Heteroplasmy Report</source>
        <translation>हेटरोप्लाज़्मी रिपोर्ट निर्यात करें</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Tab-separated values (*.tsv);;All files (*)</source>
        <translation>टैब से अलग मान (*.tsv);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not write %1: %2</source>
        <translation>%1 नहीं लिखा जा सका: %2</translation>
    </message>
</context>
<context>
    <name>PhSettingsDialog</name>
    <message>
        <location line="-185"/>
        <source>Point Heteroplasmy Settings</source>
        <translation>बिंदु हेटरोप्लाज़्मी सेटिंग्स</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find and highlight double peaks (point heteroplasmy)</source>
        <translation>दोहरे पीक (बिंदु हेटरोप्लाज़्मी) खोजें और हाइलाइट करें</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>MR: a base is reported when its secondary peak is at least this percentage of the main peak.</source>
        <translation>MR: कोई बेस तब दर्ज होता है जब उसका द्वितीयक पीक मुख्य पीक का कम से कम इतना प्रतिशत हो।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Main ratio (MR):</source>
        <translation>मुख्य अनुपात (MR):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off.</source>
        <translation>SR: हर ओर के तीन पड़ोसी बेस के द्वितीयक पीक द्वितीयक पीक के SR गुना से अधिक नहीं होने चाहिए, ताकि असली दोहरा पीक पृष्ठभूमि शोर से अलग दिखे। 100 यह फ़िल्टर बंद करता है।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Secondary ratio (SR):</source>
        <translation>द्वितीयक अनुपात (SR):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AQ: reads whose mean Phred quality in the analysed region is lower are skipped (reads without quality values are always analysed). 0 turns this filter off.</source>
        <translation>AQ: जिन रीड की विश्लेषित क्षेत्र में औसत Phred गुणवत्ता इससे कम है, वे छोड़ दिए जाते हैं (गुणवत्ता मान रहित रीड हमेशा विश्लेषित होते हैं)। 0 यह फ़िल्टर बंद करता है।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum mean quality (AQ):</source>
        <translation>न्यूनतम औसत गुणवत्ता (AQ):</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>start of each read</source>
        <translation>हर रीड की शुरुआत</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>First reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>विश्लेषण की पहली संदर्भ स्थिति (1 से, गैप गिने बिना); 0 — कोई सीमा नहीं।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region from:</source>
        <translation>क्षेत्र से:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>end of each read</source>
        <translation>हर रीड का अंत</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Last reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>विश्लेषण की अंतिम संदर्भ स्थिति (1 से, गैप गिने बिना); 0 — कोई सीमा नहीं।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region to:</source>
        <translation>क्षेत्र तक:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.</source>
        <translation>विधि: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1)। डिफ़ॉल्ट MR 20 %, SR 0.4, AQ 40। क्षेत्र केवल इस सत्र के लिए रखा जाता है।</translation>
    </message>
</context>
<context>
    <name>Primer3</name>
    <message>
        <location filename="../primer3.cpp" line="+302"/>
        <source>Primer3 (primer3_core and its primer3_config folder) was not found.</source>
        <translation>Primer3 (primer3_core और उसका primer3_config फ़ोल्डर) नहीं मिला।</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Primer3 could not be started (%1): %2</source>
        <translation>Primer3 शुरू नहीं हो सका (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Primer3 did not finish within %1 s.</source>
        <translation>Primer3 %1 सेकंड में पूरा नहीं हुआ।</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Primer3 stopped unexpectedly</source>
        <translation>Primer3 अचानक रुक गया</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 failed (exit code %1)</source>
        <translation>Primer3 विफल रहा (निकास कोड %1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 returned %1 of %2 results</source>
        <translation>Primer3 ने %2 में से %1 परिणाम लौटाए</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>the primer has no sequence</source>
        <translation>प्राइमर का कोई अनुक्रम नहीं है</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 checks primers of up to %1 nt</source>
        <translation>Primer3 %1 nt तक के प्राइमर जाँचता है</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)</source>
        <translation>Primer3 केवल A, C, G, T और N वाले प्राइमर जाँचता है (अन्य IUPAC कोड नहीं)</translation>
    </message>
</context>
<context>
    <name>PrimerDesignDialog</name>
    <message>
        <location filename="../primerdesigndialog.cpp" line="+51"/>
        <source>Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ&apos;s Tm of the same primer.</source>
        <translation>Primer3 द्वारा गणना (SantaLucia 1998, ChromaZ की तरह) «Tm शर्तें» की लवण और प्राइमर सांद्रता के साथ; Primer3 Mg²⁺ को बाँधने वाले 0.6 mM dNTP भी गिनता है, इसलिए उसका Tm आमतौर पर ChromaZ में उसी प्राइमर के Tm से 1–2 °C कम होता है।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; well below the annealing temperature is safe.</source>
        <translation>अनुमानित संरचना का गलन तापमान (Primer3 *_TH मान): जितना कम, उतना अच्छा; एनीलिंग तापमान से काफ़ी नीचे सुरक्षित है।</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Design Primers (Primer3)</source>
        <translation>प्राइमर डिज़ाइन करें (Primer3)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The consensus (bases below Q20 are avoided) or the loaded reference, without gaps</source>
        <translation>कंसेंसस (Q20 से कम बेस से बचा जाता है) या लोड किया गया संदर्भ, गैप के बिना</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Template:</source>
        <translation>टेम्पलेट:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PCR primers around the target</source>
        <translation>लक्ष्य के आसपास PCR प्राइमर</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequencing primers to cover the target</source>
        <translation>लक्ष्य को ढकने वाले अनुक्रमण प्राइमर</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check library primers</source>
        <translation>लाइब्रेरी प्राइमर जाँचें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Task:</source>
        <translation>कार्य:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>e.g. 120-480; several for sequencing: 1-120, 860-1230</source>
        <translation>जैसे 120-480; अनुक्रमण के लिए कई: 1-120, 860-1230</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Positions in the template without gaps, from 1</source>
        <translation>टेम्पलेट में गैप के बिना स्थितियाँ, 1 से</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Selection</source>
        <translation>चयन का उपयोग करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take the target from the selection in the alignment</source>
        <translation>संरेखण में चयन से लक्ष्य लें</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Target:</source>
        <translation>लक्ष्य:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>auto</source>
        <translation>स्वचालित</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>auto: the target length + 40</source>
        <translation>स्वचालित: लक्ष्य की लंबाई + 40</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>auto: the target length + 400</source>
        <translation>स्वचालित: लक्ष्य की लंबाई + 400</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>to</source>
        <translation>से</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Product size:</source>
        <translation>उत्पाद का आकार:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pairs to return:</source>
        <translation>लौटाए जाने वाले जोड़े:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases after a primer are not counted</source>
        <translation>एक ही स्ट्रैंड पर प्राइमरों के बीच की दूरी (PRIMER_SEQUENCING_SPACING); प्राइमर के बाद के पहले 50 बेस नहीं गिने जाते</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Usable read length:</source>
        <translation>उपयोगी रीड लंबाई:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tick All</source>
        <translation>सभी टिक करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Untick All</source>
        <translation>सभी टिक हटाएँ</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+19"/>
        <source>min</source>
        <translation>न्यून.</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+19"/>
        <source>opt</source>
        <translation>इष्ट.</translation>
    </message>
    <message>
        <location line="-18"/>
        <location line="+19"/>
        <source>max</source>
        <translation>अधि.</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Primer length (nt):</source>
        <translation>प्राइमर लंबाई (nt):</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Primer Tm:</source>
        <translation>प्राइमर Tm:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm शर्तें...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Select rows to see the primers as dashed arrows in the «Primer sites» row</source>
        <translation>प्राइमरों को प्राइमर स्थल पंक्ति में टूटे तीरों के रूप में देखने के लिए पंक्तियाँ चुनें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Add to Library</source>
        <translation>🎯 लाइब्रेरी में जोड़ें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the selected primers (all, when no row is selected) to the primer library as «&lt;name&gt;_F1», «&lt;name&gt;_R1», …</source>
        <translation>चुने हुए प्राइमर (कोई पंक्ति न चुनी हो तो सभी) प्राइमर लाइब्रेरी में «&lt;नाम&gt;_F1», «&lt;नाम&gt;_R1», … के रूप में जोड़ें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Table</source>
        <translation>📋 तालिका कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>बंद करें</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Select a region in the alignment first.</source>
        <translation>पहले संरेखण में कोई क्षेत्र चुनें।</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancelling…</source>
        <translation>रद्द हो रहा है…</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Consensus (%1 bp)</source>
        <translation>कंसेंसस (%1 bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reference (%1 bp)</source>
        <translation>संदर्भ (%1 bp)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>🔍 Check</source>
        <translation>🔍 जाँचें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🛠 Design</source>
        <translation>🛠 डिज़ाइन करें</translation>
    </message>
    <message numerus="yes">
        <location line="+394"/>
        <source>%n of %1 primer(s) ticked: press «Check Ticked».</source>
        <translation>
            <numerusform>%1 में से %n प्राइमर टिक है: «टिक किए गए जाँचें» दबाएँ।</numerusform>
            <numerusform>%1 में से %n प्राइमर टिक हैं: «टिक किए गए जाँचें» दबाएँ।</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>साइट: संदर्भ पर, + फ़ॉरवर्ड और − रिवर्स स्ट्रैंड, स्थान 1 से (2 तक बेमेल, अंतिम 8 बेस सटीक)।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>साइट: कंसेंसस पर, + फ़ॉरवर्ड और − रिवर्स स्ट्रैंड, स्थान 1 से (2 तक बेमेल, अंतिम 8 बेस सटीक)।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No template: binding sites are not searched.</source>
        <translation>टेम्पलेट नहीं है: बाइंडिंग साइट नहीं खोजी जातीं।</translation>
    </message>
    <message>
        <location line="-330"/>
        <source>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures are calculated by Primer3.</source>
        <translation>Na⁺ %1 mM, Mg²⁺ %2 mM, प्राइमर %3 nM — «Tm शर्तें» से; Tm और द्वितीयक संरचनाओं की गणना Primer3 करता है।</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Cannot read the target «%1»: use ranges like 120-480.</source>
        <translation>लक्ष्य «%1» पढ़ा नहीं जा सका: 120-480 जैसी श्रेणियाँ इस्तेमाल करें।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The target %1-%2 is outside the template (1-%3).</source>
        <translation>लक्ष्य %1-%2 टेम्पलेट से बाहर है (1-%3)।</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>There is no template: align reads or load a reference first.</source>
        <translation>कोई टेम्पलेट नहीं है: पहले रीड संरेखित करें या संदर्भ लोड करें।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter a target (for example 120-480) or use the selection.</source>
        <translation>कोई लक्ष्य दर्ज करें (जैसे 120-480) या चयन का उपयोग करें।</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>PCR primers are designed around one target: enter a single range.</source>
        <translation>PCR प्राइमर एक लक्ष्य के आसपास डिज़ाइन होते हैं: एक ही श्रेणी दर्ज करें।</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Design Primers</source>
        <translation>प्राइमर डिज़ाइन</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Primer3 was not found.</source>
        <translation>Primer3 नहीं मिला।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in Alignment → External Tools, or choose its folder there.</source>
        <translation>Primer3 (GPL-2.0-or-later) एक अलग प्रोग्राम है जिसे ChromaZ चलाता है पर इसमें शामिल नहीं करता। Linux: sudo apt install primer3; macOS: brew install primer3; Windows: इसे संरेखण → बाहरी प्रोग्राम में डाउनलोड करें या वहाँ इसका फ़ोल्डर चुनें।</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>External Tools...</source>
        <translation>बाहरी प्रोग्राम...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Running Primer3…</source>
        <translation>Primer3 चल रहा है…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancelled.</source>
        <translation>रद्द किया गया।</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>The template has changed: run the design again.</source>
        <translation>टेम्पलेट बदल गया है: डिज़ाइन फिर से चलाएँ।</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Left primer (5&apos;→3&apos;)</source>
        <translation>बायाँ प्राइमर (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Right primer (5&apos;→3&apos;)</source>
        <translation>दायाँ प्राइमर (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm L / R (°C)</source>
        <translation>Tm बायाँ / दायाँ (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC L / R (%)</source>
        <translation>GC बायाँ / दायाँ (%)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Product (bp)</source>
        <translation>उत्पाद (bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dimers L / R / pair (°C)</source>
        <translation>डाइमर बायाँ / दायाँ / जोड़ा (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Hairpins L / R (°C)</source>
        <translation>हेयरपिन बायाँ / दायाँ (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+30"/>
        <source>Penalty</source>
        <translation>दंड</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C
Self-dimers L any %5 / 3&apos; %6, R any %7 / 3&apos; %8; pair any %9 / 3&apos; %10 °C
3&apos; end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14</source>
        <translation>बायाँ %1 (+), दायाँ %2 (−); उत्पाद %3 bp, उत्पाद Tm %4 °C
स्व-डाइमर बायाँ कोई भी %5 / 3&apos; %6, दायाँ कोई भी %7 / 3&apos; %8; जोड़ा कोई भी %9 / 3&apos; %10 °C
3&apos; सिरे का ΔG बायाँ %11, दायाँ %12 kcal/mol; दंड बायाँ %13, दायाँ %14</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Primer3 found no primer pairs.</source>
        <translation>Primer3 को कोई प्राइमर जोड़ा नहीं मिला।</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n primer pair(s) (best first).</source>
        <translation>
            <numerusform>%n प्राइमर जोड़ा (सबसे अच्छा पहले)।</numerusform>
            <numerusform>%n प्राइमर जोड़े (सबसे अच्छे पहले)।</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Primer (5&apos;→3&apos;)</source>
        <translation>प्राइमर (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>स्ट्रैंड</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position</source>
        <translation>स्थिति</translation>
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
        <translation>डाइमर कोई भी / 3&apos; (°C)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>Hairpin (°C)</source>
        <translation>हेयरपिन (°C)</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Reads %1 from %2; 3&apos; end ΔG %3 kcal/mol</source>
        <translation>%2 से %1 पढ़ता है; 3&apos; सिरे का ΔG %3 kcal/mol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>leftwards (reverse strand)</source>
        <translation>बाईं ओर (रिवर्स स्ट्रैंड)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>rightwards (forward strand)</source>
        <translation>दाईं ओर (फ़ॉरवर्ड स्ट्रैंड)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Primer3 found no sequencing primers.</source>
        <translation>Primer3 को कोई अनुक्रमण प्राइमर नहीं मिला।</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n sequencing primer(s) (forward reads rightwards, reverse leftwards).</source>
        <translation>
            <numerusform>%n अनुक्रमण प्राइमर (फ़ॉरवर्ड दाईं ओर, रिवर्स बाईं ओर पढ़ते हैं)।</numerusform>
            <numerusform>%n अनुक्रमण प्राइमर (फ़ॉरवर्ड दाईं ओर, रिवर्स बाईं ओर पढ़ते हैं)।</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer</source>
        <translation>प्राइमर</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>अनुक्रम (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (strand, position)</source>
        <translation>साइट (स्ट्रैंड, स्थान)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>3&apos; end ΔG (kcal/mol)</source>
        <translation>3&apos; सिरे का ΔG (kcal/mol)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Notes</source>
        <translation>टिप्पणियाँ</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>not checked (Primer3 stopped earlier)</source>
        <translation>जाँचा नहीं गया (Primer3 पहले रुक गया)</translation>
    </message>
    <message numerus="yes">
        <location line="-236"/>
        <source>Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3&apos; end stability); %n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.</source>
        <translation>
            <numerusform>Primer3 से जाँचने के लिए लाइब्रेरी प्राइमर टिक करें (Tm, GC, सेल्फ़-डाइमर, हेयरपिन, 3&apos; सिरे की स्थिरता); %n टिक है। टेम्पलेट पर बाइंडिंग साइट तुरंत दिखती हैं; उन्हें संरेखण में देखने के लिए पंक्तियाँ चुनें।</numerusform>
            <numerusform>Primer3 से जाँचने के लिए लाइब्रेरी प्राइमर टिक करें (Tm, GC, सेल्फ़-डाइमर, हेयरपिन, 3&apos; सिरे की स्थिरता); %n टिक हैं। टेम्पलेट पर बाइंडिंग साइट तुरंत दिखती हैं; उन्हें संरेखण में देखने के लिए पंक्तियाँ चुनें।</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check Ticked</source>
        <translation>🔍 टिक किए गए जाँचें</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter the target and press «Design» for PCR primer pairs.</source>
        <translation>लक्ष्य दर्ज करें और PCR प्राइमर जोड़ियों के लिए «डिज़ाइन करें» दबाएँ।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter the target(s) and press «Design» for sequencing primers.</source>
        <translation>लक्ष्य (एक या अधिक) दर्ज करें और सीक्वेंसिंग प्राइमरों के लिए «डिज़ाइन करें» दबाएँ।</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Tick the primers to check in the first column.</source>
        <translation>जाँचने वाले प्राइमर पहले कॉलम में टिक करें।</translation>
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
        <translation>कोई परिणाम नहीं</translation>
    </message>
    <message numerus="yes">
        <location line="+126"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (%2 स्ट्रैंड), %n बेमेल</numerusform>
            <numerusform>%1 (%2 स्ट्रैंड), %n बेमेल</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>रिवर्स</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>फ़ॉरवर्ड</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No binding site on the template (up to 2 mismatches, the last 8 bases exact)</source>
        <translation>टेम्पलेट पर कोई बाइंडिंग साइट नहीं (2 तक बेमेल, अंतिम 8 बेस सटीक)</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%n primer(s) checked</source>
        <translation>
            <numerusform>%n प्राइमर जाँचा गया</numerusform>
            <numerusform>%n प्राइमर जाँचे गए</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n not checked (see Notes)</source>
        <translation>
            <numerusform>, %n नहीं जाँचा गया (टिप्पणियाँ देखें)</numerusform>
            <numerusform>, %n नहीं जाँचे गए (टिप्पणियाँ देखें)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Warning: %1</source>
        <translation>चेतावनी: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tick to check this primer with Primer3</source>
        <translation>इस प्राइमर को Primer3 से जाँचने के लिए टिक करें</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>reference</source>
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>consensus</source>
        <translation>कंसेंसस</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Primer3 %1, %2 %3 (%4), Tm %5 °C</source>
        <translation>Primer3 %1, %2 %3 (%4), Tm %5 °C</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PCR pair %1, product %2 bp</source>
        <translation>PCR जोड़ा %1, उत्पाद %2 bp</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>sequencing primer</source>
        <translation>अनुक्रमण प्राइमर</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n primer(s) added to the library (%1).</source>
        <translation>
            <numerusform>%n प्राइमर लाइब्रेरी में जोड़ा गया (%1)।</numerusform>
            <numerusform>%n प्राइमर लाइब्रेरी में जोड़े गए (%1)।</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These primers are already in the library.</source>
        <translation>ये प्राइमर पहले से लाइब्रेरी में हैं।</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n row(s) copied as tab-separated text.</source>
        <translation>
            <numerusform>%n पंक्ति टैब से अलग किए गए पाठ के रूप में कॉपी हुई।</numerusform>
            <numerusform>%n पंक्तियाँ टैब से अलग किए गए पाठ के रूप में कॉपी हुईं।</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrimersTab</name>
    <message>
        <location filename="../primerstab.cpp" line="+55"/>
        <source>Add...</source>
        <translation>जोड़ें...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add a primer by name and sequence</source>
        <translation>नाम और अनुक्रम से प्राइमर जोड़ें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste</source>
        <translation>चिपकाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from the clipboard: lines «name&lt;TAB&gt;sequence» or FASTA</source>
        <translation>क्लिपबोर्ड से प्राइमर जोड़ें: «नाम&lt;TAB&gt;अनुक्रम» पंक्तियाँ या FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Import FASTA...</source>
        <translation>FASTA आयात करें...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from a FASTA file</source>
        <translation>FASTA फ़ाइल से प्राइमर जोड़ें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export FASTA...</source>
        <translation>FASTA निर्यात करें...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the selected primers (or all) as FASTA</source>
        <translation>चुने हुए प्राइमर (या सभी) FASTA के रूप में सहेजें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>हटाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Remove the selected own primers (built-in primers can only be hidden)</source>
        <translation>चुने हुए अपने प्राइमर हटाएँ (अंतर्निहित प्राइमर केवल छिपाए जा सकते हैं)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Show</source>
        <translation>दिखाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name</source>
        <translation>नाम</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>अनुक्रम (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>लंबाई</translation>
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
        <translation>स्थल (संदर्भ)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Cons)</source>
        <translation>स्थल (कंसेंसस)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>टिप्पणी</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the binding sites in the «Primer sites» row and use the primer for vector trimming (the Primer3 check uses the selected rows instead)</source>
        <translation>«प्राइमर» पंक्ति में बाइंडिंग साइट दिखाएँ और प्राइमर को वेक्टर ट्रिमिंग के लिए इस्तेमाल करें (Primer3 जाँच इसके बजाय चुनी गई पंक्तियाँ लेती है)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Binding sites: + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact); double-click a row to show its first site</source>
        <translation>बाइंडिंग साइट: + फ़ॉरवर्ड और − रिवर्स स्ट्रैंड, स्थान 1 से (2 तक बेमेल, अंतिम 8 बेस सटीक); किसी पंक्ति पर डबल-क्लिक से उसकी पहली साइट दिखती है</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)</source>
        <translation>«Tm शर्तें» के साथ निकटतम-पड़ोसी Tm (🎯 प्राइमर मेनू)</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Built-in primer (Addgene sequencing primers list): can be hidden, not removed</source>
        <translation>अंतर्निहित प्राइमर (Addgene अनुक्रमण प्राइमर सूची): छिपाया जा सकता है, हटाया नहीं जा सकता</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Added for this session (--primers): not saved</source>
        <translation>इस सत्र के लिए जोड़ा गया (--primers): सहेजा नहीं जाता</translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (%2 स्ट्रैंड), %n बेमेल</numerusform>
            <numerusform>%1 (%2 स्ट्रैंड), %n बेमेल</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>रिवर्स</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>फ़ॉरवर्ड</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>built-in</source>
        <translation>अंतर्निहित</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>built-in: %1</source>
        <translation>अंतर्निहित: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>this session: %1</source>
        <translation>यह सत्र: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n primer(s), %1 shown</source>
        <translation>
            <numerusform>%n प्राइमर, %1 दिखाए गए</numerusform>
            <numerusform>%n प्राइमर, %1 दिखाए गए</numerusform>
        </translation>
    </message>
    <message>
        <location line="+43"/>
        <location line="+14"/>
        <location line="+10"/>
        <source>Add Primer</source>
        <translation>प्राइमर जोड़ें</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>5&apos;→3&apos;, IUPAC codes allowed</source>
        <translation>5&apos;→3&apos;, IUPAC कोड की अनुमति है</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>नाम:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence:</source>
        <translation>अनुक्रम:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>टिप्पणी:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N).</source>
        <translation>नाम और IUPAC न्यूक्लियोटाइड कोड (A C G T R Y S W K M B D H V N) का अनुक्रम दर्ज करें।</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This primer is already in the library.</source>
        <translation>यह प्राइमर पहले से लाइब्रेरी में है।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste Primers</source>
        <translation>प्राइमर चिपकाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The clipboard has no primers: expected lines «name&lt;TAB&gt;sequence» or FASTA.</source>
        <translation>क्लिपबोर्ड में कोई प्राइमर नहीं है: «नाम&lt;TAB&gt;अनुक्रम» पंक्तियाँ या FASTA अपेक्षित हैं।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> · %1 pasted</source>
        <translation> · %1 चिपकाए गए</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+2"/>
        <source>Import Primers</source>
        <translation>प्राइमर आयात करें</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)</source>
        <translation>FASTA (*.fasta *.fa *.fas *.txt);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be read:
</source>
        <translation>फ़ाइल पढ़ी नहीं जा सकी:
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No primers were found in the file.</source>
        <translation>फ़ाइल में कोई प्राइमर नहीं मिला।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 of %2 primers added (the others are already in the library).</source>
        <translation>%2 में से %1 प्राइमर जोड़े गए (बाकी पहले से लाइब्रेरी में हैं)।</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+4"/>
        <source>Export Primers</source>
        <translation>प्राइमर निर्यात करें</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
</source>
        <translation>फ़ाइल नहीं लिखी जा सकी:
</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Remove Primers</source>
        <translation>प्राइमर हटाएँ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Built-in primers cannot be removed; untick «Show» to hide them.</source>
        <translation>अंतर्निहित प्राइमर हटाए नहीं जा सकते; उन्हें छिपाने के लिए «दिखाएँ» से निशान हटाएँ।</translation>
    </message>
</context>
<context>
    <name>SnapGene</name>
    <message>
        <location filename="../snapgene.cpp" line="+128"/>
        <source>The file could not be opened.</source>
        <translation>फ़ाइल नहीं खुल सकी।</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file is larger than 50 MB.</source>
        <translation>फ़ाइल 50 MB से बड़ी है।</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The file is damaged (a truncated packet header).</source>
        <translation>फ़ाइल दूषित है (पैकेट हेडर अधूरा है)।</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file is damaged (a packet is longer than the rest of the file).</source>
        <translation>फ़ाइल दूषित है (पैकेट फ़ाइल के बाकी हिस्से से लंबा है)।</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+23"/>
        <source>This is not a SnapGene .dna file.</source>
        <translation>यह SnapGene .dna फ़ाइल नहीं है।</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>The DNA packet is empty.</source>
        <translation>DNA पैकेट खाली है।</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>The file has no DNA sequence.</source>
        <translation>फ़ाइल में कोई DNA अनुक्रम नहीं है।</translation>
    </message>
</context>
<context>
    <name>ToolIO</name>
    <message>
        <location filename="../samalign.cpp" line="+175"/>
        <source>Could not write %1: %2</source>
        <translation>%1 नहीं लिखा जा सका: %2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 could not be started (%2): %3</source>
        <translation>%1 शुरू नहीं हो सका (%2): %3</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 stopped unexpectedly%2</source>
        <translation>%1 अचानक रुक गया%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 failed (exit code %2)%3</source>
        <translation>%1 विफल रहा (निकास कोड %2)%3</translation>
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
        <translation>Neighbor-Joining: बिना जड़ वाला ट्री, जिसकी जड़ संदर्भ पर या सबसे लंबे पथ के मध्य में रखी जाती है; UPGMA: जड़ वाला ट्री जो स्थिर दर मानता है</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Jukes–Cantor</source>
        <translation>Jukes–Cantor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>p-distance</source>
        <translation>p-दूरी</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Distance: share of differing bases (p-distance) or its Jukes–Cantor correction for multiple substitutions. Only columns where both sequences have A, C, G or T are compared</source>
        <translation>दूरी: भिन्न बेसों का अनुपात (p-दूरी) या बहु-प्रतिस्थापन के लिए उसका Jukes–Cantor सुधार। केवल वे कॉलम तुलना किए जाते हैं जहाँ दोनों अनुक्रमों में A, C, G या T हो</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Min overlap:</source>
        <translation> न्यूनतम ओवरलैप:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> bp</source>
        <translation> bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree</source>
        <translation>अनुक्रमों की एक जोड़ी के लिए तुलना किए गए कॉलमों की न्यूनतम संख्या; कम ओवरलैप वाले अनुक्रम ट्री में शामिल नहीं होते</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reference</source>
        <translation>संदर्भ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reference to the tree and root the Neighbor-Joining tree at it</source>
        <translation>संदर्भ को ट्री में जोड़ें और Neighbor-Joining ट्री की जड़ उस पर रखें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reads below the line</source>
        <translation>रेखा के नीचे के रीड्स</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reads below the red line (not in the contig), in red</source>
        <translation>लाल रेखा के नीचे के रीड्स (कॉन्टिग में नहीं) लाल रंग में जोड़ें</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📤 Export</source>
        <translation>📤 निर्यात</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Newick</source>
        <translation>Newick कॉपी करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Newick...</source>
        <translation>Newick सहेजें...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Image (PNG, PDF)...</source>
        <translation>छवि सहेजें (PNG, PDF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Distance Matrix</source>
        <translation>दूरी मैट्रिक्स कॉपी करें</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Too many sequences for a tree: %1 (at most %2)</source>
        <translation>ट्री के लिए बहुत अधिक अनुक्रम: %1 (अधिकतम %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>A tree needs at least 2 sequences that overlap by %n column(s) or more</source>
        <translation>
            <numerusform>ट्री के लिए कम से कम 2 अनुक्रम चाहिए जिनका ओवरलैप %n कॉलम या अधिक हो</numerusform>
            <numerusform>ट्री के लिए कम से कम 2 अनुक्रम चाहिए जिनका ओवरलैप %n कॉलम या अधिक हो</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n sequence(s)</source>
        <translation>
            <numerusform>%n अनुक्रम</numerusform>
            <numerusform>%n अनुक्रम</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rooted at the reference</source>
        <translation>जड़ संदर्भ पर</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>midpoint root</source>
        <translation>मध्य-बिंदु जड़</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>scale: substitutions per site</source>
        <translation>स्केल: प्रति स्थान प्रतिस्थापन</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>scale: differences per site</source>
        <translation>स्केल: प्रति स्थान अंतर</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>not in the tree (overlap &lt; %1 bp): %2</source>
        <translation>ट्री में नहीं (ओवरलैप &lt; %1 bp): %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Save Tree (Newick)</source>
        <translation>ट्री सहेजें (Newick)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Newick (*.nwk *.newick *.tree);;All Files (*)</source>
        <translation>Newick (*.nwk *.newick *.tree);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+49"/>
        <source>Save Tree</source>
        <translation>ट्री सहेजें</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+49"/>
        <source>Could not write %1</source>
        <translation>%1 नहीं लिखा जा सका</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Save Tree Image</source>
        <translation>ट्री की छवि सहेजें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png);;PDF (*.pdf)</source>
        <translation>PNG छवि (*.png);;PDF (*.pdf)</translation>
    </message>
</context>
<context>
    <name>TreeView</name>
    <message>
        <location line="-203"/>
        <source>Click to show the sequence in the alignment</source>
        <translation>संरेखण में अनुक्रम दिखाने के लिए क्लिक करें</translation>
    </message>
</context>
<context>
    <name>TrimSettingsDialog</name>
    <message>
        <location filename="../trimsettingsdialog.cpp" line="+12"/>
        <source>Trim Settings</source>
        <translation>ट्रिम सेटिंग्स</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings.</source>
        <translation>«✂ गुणवत्ता से ट्रिम» इन सेटिंग्स से सभी रीड के कम गुणवत्ता वाले सिरे एक साथ ट्रिम करता है।</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott (error limit)</source>
        <translation>Mott (त्रुटि सीमा)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred threshold</source>
        <translation>Phred सीमा</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);
Phred threshold cuts bases below the threshold from both ends</source>
        <translation>Mott रीड का वह हिस्सा रखता है जिसमें गुणवत्ता का सबसे अच्छा संतुलन हो (संशोधित Mott एल्गोरिदम);
Phred सीमा दोनों सिरों से सीमा से कम बेस काट देती है</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Method:</source>
        <translation>विधि:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)</source>
        <translation>इस सीमा से अधिक त्रुटि संभावना वाले बेस रखे जाने वाले हिस्से के विरुद्ध गिने जाते हैं (0.05 ≈ Phred 13)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error limit:</source>
        <translation>त्रुटि सीमा:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Minimum Phred:</source>
        <translation>न्यूनतम Phred:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> bases</source>
        <translation> बेस</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no limit</source>
        <translation>कोई सीमा नहीं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads that would become shorter are not trimmed; they are listed in the status bar</source>
        <translation>जो रीड छोटे हो जाते, उन्हें ट्रिम नहीं किया जाता; वे स्टेटस बार में सूचीबद्ध होते हैं</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep reads whole if shorter than:</source>
        <translation>इससे छोटे रीड पूरे रखें:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim reads when loading</source>
        <translation>लोड करते समय रीड ट्रिम करें</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New reads are trimmed with these settings before they are aligned (one Undo step with the loading)</source>
        <translation>नए रीड संरेखण से पहले इन सेटिंग्स से ट्रिम होते हैं (लोडिंग के साथ एक पूर्ववत चरण)</translation>
    </message>
</context>
<context>
    <name>VirtualGelDialog</name>
    <message>
        <location filename="../virtualgel.cpp" line="+39"/>
        <source>Virtual Gel — restriction digest</source>
        <translation>वर्चुअल जेल — प्रतिबंध पाचन</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Select enzymes (up to %3):</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;एंजाइम चुनें (%3 तक):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter enzymes…</source>
        <translation>एंजाइम फ़िल्टर करें…</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>%1  (%n cut(s))</source>
        <translation>
            <numerusform>%1  (%n कट)</numerusform>
            <numerusform>%1  (%n कट)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Circular molecule (plasmid)</source>
        <translation>वृत्ताकार अणु (प्लाज़्मिड)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add undigested lane</source>
        <translation>बिना पाचन वाली लेन जोड़ें</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Save gel as PNG…</source>
        <translation>जेल को PNG के रूप में सहेजें…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>बंद करें</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save gel image</source>
        <translation>जेल छवि सहेजें</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Virtual Gel</source>
        <translation>वर्चुअल जेल</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not save:
%1</source>
        <translation>सहेजा नहीं जा सका:
%1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Uncut</source>
        <translation>बिना कट</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncut: %1 bp
</source>
        <translation>बिना कट: %1 bp
</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%1 (%n cut(s) at %2): %3 bp
</source>
        <translation>
            <numerusform>%1 (%2 पर %n कट): %3 bp
</numerusform>
            <numerusform>%1 (%2 पर %n कट): %3 bp
</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Only the first %1 selected enzymes are shown.</source>
        <translation>केवल पहले %1 चुने हुए एंजाइम दिखाए गए हैं।</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select one or more enzymes in the list.</source>
        <translation>सूची में एक या अधिक एंजाइम चुनें।</translation>
    </message>
</context>
</TS>
