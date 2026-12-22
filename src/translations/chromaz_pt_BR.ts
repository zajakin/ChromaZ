<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="pt_BR">
<context>
    <name>Ab1Parser</name>
    <message>
        <location filename="../ab1parser.cpp" line="+101"/>
        <source>Failed to open SCF file</source>
        <translation>Não foi possível abrir o arquivo SCF</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Invalid SCF format</source>
        <translation>Formato SCF inválido</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Unsupported SCF sample size</source>
        <translation>Tamanho de amostra SCF não suportado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Corrupt SCF header</source>
        <translation>Cabeçalho SCF corrompido</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Truncated SCF samples</source>
        <translation>Amostras SCF truncadas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Truncated SCF bases</source>
        <translation>Bases SCF truncadas</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>SCF contains no bases</source>
        <translation>O arquivo SCF não contém bases</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to open file</source>
        <translation>Não foi possível abrir o arquivo</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Corrupt ABIF directory</source>
        <translation>Diretório ABIF corrompido</translation>
    </message>
    <message>
        <location line="+109"/>
        <source>No sequence found in AB1 file</source>
        <translation>Nenhuma sequência encontrada no arquivo AB1</translation>
    </message>
</context>
<context>
    <name>AlignJob</name>
    <message>
        <location filename="../alignjob.cpp" line="+35"/>
        <source>Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), a shorter reference, or fewer threads.</source>
        <translation>Memória insuficiente para o alinhamento. Use o algoritmo Wavefront (WFA), Bowtie 2 ou minimap2 (eles precisam de uma referência carregada), uma referência mais curta ou menos threads.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location line="+568"/>
        <source>Alignment failed: %1</source>
        <translation>O alinhamento falhou: %1</translation>
    </message>
    <message>
        <location line="-533"/>
        <source>The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.</source>
        <translation>O algoritmo %1 precisa aqui de cerca de %2 de memória para alinhar uma leitura (referência de %3 bp, leitura mais longa de %4 bp), mais que o limite de %5. Use o algoritmo Wavefront (WFA), Bowtie 2 ou minimap2 (eles precisam de uma referência carregada) ou uma referência mais curta.</translation>
    </message>
    <message>
        <location line="+221"/>
        <source>%1 aligns reads to a reference sequence: load one first (Load Reference).</source>
        <translation>%1 alinha as leituras a uma sequência de referência: carregue uma primeiro («Carregar referência»).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.</source>
        <translation>%1 não foi encontrado. Instale-o (Alinhamento → Programas externos…) ou escolha outro algoritmo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.</source>
        <translation>minimap2 %1 é antigo demais: é necessária a versão 2.%2 ou posterior; atualize o minimap2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unknown version)</source>
        <translation>(versão desconhecida)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The %1 preset needs minimap2 2.%2 or later (installed: %3).</source>
        <translation>A predefinição %1 precisa do minimap2 2.%2 ou posterior (instalado: %3).</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>%1 failed.</source>
        <translation>%1 falhou.</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>%1: %2 aligned, %3 not aligned</source>
        <translation>%1: %2 alinhadas, %3 não alinhadas</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n long read(s) clipped at the reference ends</source>
        <translation>
            <numerusform>; %n leitura longa aparada nas extremidades da referência</numerusform>
            <numerusform>; %n leituras longas aparadas nas extremidades da referência</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Alignment failed.</source>
        <translation>O alinhamento falhou.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Choosing seed orientation</source>
        <translation>Escolhendo a orientação da leitura semente</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>threads limited to %1 to fit the memory budget</source>
        <translation>threads limitadas a %1 para caber na memória</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Progressive multiple alignment</source>
        <translation>Alinhamento múltiplo progressivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The progressive multiple alignment failed.</source>
        <translation>O alinhamento múltiplo progressivo falhou.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Aligning reads</source>
        <translation>Alinhando leituras</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Refining consensus (round %1)</source>
        <translation>Refinando o consenso (rodada %1)</translation>
    </message>
    <message numerus="yes">
        <location line="+46"/>
        <source>Contig %1, %n read(s) left: %2</source>
        <translation>
            <numerusform>Contig %1, resta %n leitura: %2</numerusform>
            <numerusform>Contig %1, restam %n leituras: %2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BookmarksTab</name>
    <message>
        <location filename="../bookmarkstab.cpp" line="+23"/>
        <source>Delete</source>
        <translation>Excluir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete the selected bookmarks (Delete)</source>
        <translation>Excluir os marcadores selecionados (Delete)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Position</source>
        <translation>Posição</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Comprimento</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>With a user reference a bookmark follows its reference positions after re-alignment; with the automatic contig it stays in its column and may move. Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.</source>
        <translation>Com uma referência própria, um marcador acompanha suas posições na referência após o realinhamento; com o contig automático, ele fica na sua coluna e pode se deslocar. Ctrl+B — definir ou remover, F2 — nota, Ctrl+Alt+→ / ← — próximo e anterior.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No bookmarks (Ctrl+B sets one on the selection)</source>
        <translation>Nenhum marcador (Ctrl+B coloca um na seleção)</translation>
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
        <translation>O Bowtie 2 não foi encontrado (bowtie2-align-s e bowtie2-build-s).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not create a temporary folder for Bowtie 2: %1</source>
        <translation>Não foi possível criar uma pasta temporária para o Bowtie 2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2: building index</source>
        <translation>Bowtie 2: criando o índice</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bowtie 2: aligning reads</source>
        <translation>Bowtie 2: alinhando leituras</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2 did not write its result (%1).</source>
        <translation>O Bowtie 2 não gravou seu resultado (%1).</translation>
    </message>
</context>
<context>
    <name>ContigWidget</name>
    <message>
        <location filename="../contigwidget.cpp" line="+101"/>
        <source>sequence is too short</source>
        <translation>a sequência é curta demais</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>only unambiguous A/C/G/T bases are supported</source>
        <translation>só são suportadas bases inequívocas A/C/G/T</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>primer concentration is not set</source>
        <translation>a concentração do primer não foi definida</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>salt concentration is not set</source>
        <translation>a concentração de sal não foi definida</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unsupported dinucleotide</source>
        <translation>dinucleotídeo não suportado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>thermodynamic model is not applicable</source>
        <translation>o modelo termodinâmico não é aplicável</translation>
    </message>
    <message>
        <location line="+413"/>
        <source>Restriction Enzymes</source>
        <translation>Enzimas de restrição</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No restriction enzymes loaded in database.</source>
        <translation>Nenhuma enzima de restrição carregada no banco de dados.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select Restriction Enzymes to Display</source>
        <translation>Escolher as enzimas de restrição exibidas</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Filter:</source>
        <translation>🔍 Filtro:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)...</source>
        <translation>Digite o nome da enzima ou um alias (p. ex., EcoRI, PsiI, BamHI)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> Count sites in:</source>
        <translation> Contar sítios em:</translation>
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
        <translation>Referência</translation>
    </message>
    <message>
        <location line="-4996"/>
        <source>Enzyme</source>
        <translation>Enzima</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Site</source>
        <translation>Sítio</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites</source>
        <translation>Sítios</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Selected: &lt;b&gt;%1&lt;/b&gt; / %2 enzymes</source>
        <translation>Selecionadas: &lt;b&gt;%1&lt;/b&gt; / %2 enzimas</translation>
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
        <translation>Inverter</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Unique cutters</source>
        <translation>Cortam uma vez</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Two cutters</source>
        <translation>Cortam duas vezes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Non-cutters</source>
        <translation>Não cortam</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Site ≥ 6 bp</source>
        <translation>Sítio ≥ 6 bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)</source>
        <translation>Manter só as enzimas marcadas cujo sítio tem pelo menos 6 bases definidas (após «Cortam uma vez»: enzimas de corte único com sítio de 6+)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set:</source>
        <translation>Conjunto:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>— choose a saved set —</source>
        <translation>— escolha um conjunto salvo —</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save as...</source>
        <translation>Salvar como...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Excluir</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save Enzyme Set</source>
        <translation>Salvar conjunto de enzimas</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name of the set:</source>
        <translation>Nome do conjunto:</translation>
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
        <translation>ORF selecionada</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Sequence &amp; Protein Properties</source>
        <translation>Propriedades da sequência e da proteína</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Length:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC Content:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT Content:&lt;/b&gt; %3%</source>
        <translation>&lt;b&gt;Comprimento:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Teor de GC:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Teor de AT:&lt;/b&gt; %3%</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tm, Wallace rule:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); intended for &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC formula:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)&lt;/span&gt;</source>
        <translation>&lt;b&gt;Tm, regra de Wallace:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); para &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, fórmula de GC:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; para ≥ 14 nt)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amount</source>
        <translation>Quantidade</translation>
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
        <translation>5&apos;-trifosfato (RNA transcrito)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧮 Open in Calculators</source>
        <translation>🧮 Abrir nas calculadoras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)</source>
        <translation>Abrir as calculadoras de laboratório com esta sequência (diluição, ligação, montagem, absorbância…)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>5&apos; end:</source>
        <translation>Extremidade 5&apos;:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Not available: the selection has characters other than IUPAC nucleotide codes.</source>
        <translation>Indisponível: a seleção tem caracteres que não são códigos de nucleotídeos IUPAC.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Molecular weight:&lt;/b&gt; single strand %1 g/mol, double strand %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</source>
        <translation>&lt;b&gt;Peso molecular:&lt;/b&gt; fita simples %1 g/mol, fita dupla %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (fita simples, pela composição de bases): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)</source>
        <translation>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 cópias (fita simples); %3 pmol = %4 cópias (fita dupla)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Nucleotide Sequence (with 1-based coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Sequência de nucleotídeos (coordenadas a partir de 1):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations</source>
        <translation>Tm por vizinhos mais próximos (SantaLucia 1998): informe as concentrações de sal e de primer</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Na⁺ / K⁺ concentration:</source>
        <translation>Concentração de Na⁺ / K⁺:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺ concentration (optional):</source>
        <translation>Concentração de Mg²⁺ (opcional):</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer concentration:</source>
        <translation>Concentração de primer:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate.</source>
        <translation>Informe as concentrações de Na⁺ (ou Mg²⁺) e de primer para calcular.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not available: %1</source>
        <translation>Indisponível: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;br&gt;&lt;i&gt;Self-complementary sequence (symmetry correction applied).&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Sequência autocomplementar (correção de simetria aplicada).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;br&gt;&lt;i&gt;The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;O modelo de vizinhos mais próximos é confiável para oligonucleotídeos de até cerca de 60 nt.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Tm (nearest-neighbor): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Monovalent-equivalent cation concentration: %5 mM%6</source>
        <translation>&lt;b&gt;Tm (vizinhos mais próximos): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (corrigida para sal), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Concentração equivalente de cátions monovalentes: %5 mM%6</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>&lt;b&gt;GC Content Profile&lt;/b&gt; (Sliding window: %1 bp, baseline: 50%):</source>
        <translation>&lt;b&gt;Perfil do teor de GC&lt;/b&gt; (janela deslizante: %1 bp, linha de base: 50%):</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🧬 Nucleotide Properties</source>
        <translation>🧬 Propriedades dos nucleotídeos</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Translated Length:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molecular Weight:&lt;/b&gt; %2 Da (~%3 kDa)</source>
        <translation>&lt;b&gt;Comprimento traduzido:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Peso molecular:&lt;/b&gt; %2 Da (~%3 kDa)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Charge at pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK values, as ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) with all Cys in cystines, %4 with all Cys reduced &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)&lt;/span&gt;</source>
        <translation>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Carga em pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(valores de pK de Bjellqvist, como no ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) com todas as Cys em cistinas, %4 com todas as Cys reduzidas &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cistina 125; Pace et al. 1995)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;br&gt;&lt;b&gt;Composition:&lt;/b&gt; </source>
        <translation>&lt;br&gt;&lt;b&gt;Composição:&lt;/b&gt; </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Protein Sequence (%1, N- to C-terminus, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Sequência da proteína (%1, do N- ao C-terminal, com coordenadas):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Translated Protein Sequence (Frame +1, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;Sequência da proteína traduzida (quadro +1, com coordenadas):&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Kyte-Doolittle Hydrophobicity Profile&lt;/b&gt; (Window: %1 aa, neutral: 0.0):</source>
        <translation>&lt;b&gt;Perfil de hidrofobicidade de Kyte-Doolittle&lt;/b&gt; (janela: %1 aa, neutro: 0.0):</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▲ Hydrophobic</source>
        <translation>▲ Hidrofóbico</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>▼ Hydrophilic</source>
        <translation>▼ Hidrofílico</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧪 Protein Properties (%1)</source>
        <translation>🧪 Propriedades da proteína (%1)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🧪 Protein Properties (Frame +1)</source>
        <translation>🧪 Propriedades da proteína (quadro +1)</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped</source>
        <translation>GenBank: %1 anotações da referência transferidas; %2 cobertas só em parte pelo consenso foram ignoradas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>GenBank: %1 reference features transferred</source>
        <translation>GenBank: %1 anotações da referência transferidas</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export GenBank File</source>
        <translation>Exportar arquivo GenBank</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GenBank Files (*.gb *.gbk);;All Files (*)</source>
        <translation>Arquivos GenBank (*.gb *.gbk);;Todos os arquivos (*)</translation>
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
        <translation>Nada foi exportado: não há sequência consenso ou não foi possível gravar o arquivo:
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print &amp; Export Alignment Report</source>
        <translation>Imprimir e exportar o relatório do alinhamento</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Output Target</source>
        <translation>Destino</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as PDF Document (*.pdf)</source>
        <translation>Salvar como documento PDF (*.pdf)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send to System / Physical Printer</source>
        <translation>Enviar para a impressora do sistema / física</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+3799"/>
        <source>Browse...</source>
        <translation>Procurar...</translation>
    </message>
    <message>
        <location line="-3791"/>
        <location line="+82"/>
        <location line="+5"/>
        <source>Export PDF Report</source>
        <translation>Exportar relatório PDF</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>PDF Files (*.pdf)</source>
        <translation>Arquivos PDF (*.pdf)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Included Content</source>
        <translation>Conteúdo incluído</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Print chromatogram peak curves (Traces)</source>
        <translation>Imprimir as curvas dos picos do cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print Phred quality bars</source>
        <translation>Imprimir as barras de qualidade Phred</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print translated amino acid frames (ORF A &amp;&amp; B)</source>
        <translation>Imprimir os quadros de aminoácidos traduzidos (ORF A e B)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Reference sequence</source>
        <translation>Incluir a sequência de referência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Consensus sequence</source>
        <translation>Incluir a sequência consenso</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bases per line / block:</source>
        <translation>Bases por linha / bloco:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Full Report (Traces + ORFs)</source>
        <translation>Relatório completo (cromatogramas e ORFs)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequences Only (Compact)</source>
        <translation>Só sequências (compacto)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Print / Export</source>
        <translation>Imprimir / exportar</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a file name for the PDF report.</source>
        <translation>Informe um nome de arquivo para o relatório PDF.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The PDF report could not be written to:
</source>
        <translation>Não foi possível gravar o relatório PDF em:
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
Check that the folder exists and is writable, and that the file is not open in another program.</source>
        <translation>
Verifique se a pasta existe e permite gravação e se o arquivo não está aberto em outro programa.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Export Completed</source>
        <translation>Exportação concluída</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>PDF report successfully generated:
</source>
        <translation>Relatório PDF gerado:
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
        <translation>Não foi possível enviar o relatório para a impressora.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Block %1 (Bases %2 - %3)</source>
        <translation>Bloco %1 (bases %2 - %3)</translation>
    </message>
    <message>
        <location line="+312"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, limite de erro %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred &lt; %1</source>
        <translation>Phred &lt; %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quality trimming (%1): %2 of %3 reads trimmed</source>
        <translation>Aparagem por qualidade (%1): %2 de %3 leituras aparadas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>; kept whole (would be shorter than %1 bases): %2</source>
        <translation>; mantidas inteiras (ficariam menores que %1 bases): %2</translation>
    </message>
    <message>
        <location line="+180"/>
        <source>The file could not be opened for writing: %1</source>
        <translation>Não foi possível abrir o arquivo para gravação: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The project is too large to save: %1 MB of data, the limit is %2 MB. Remove some reads (for example, those not included in the contig) and try again.</source>
        <translation>O projeto é grande demais para salvar: %1 MB de dados, o limite é %2 MB. Remova algumas leituras (por exemplo, as que não estão no contig) e tente de novo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The project data could not be compressed within the size limit.</source>
        <translation>Não foi possível compactar os dados do projeto dentro do limite de tamanho.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Writing failed: %1</source>
        <translation>Falha na gravação: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be saved: %1</source>
        <translation>Não foi possível salvar o arquivo: %1</translation>
    </message>
    <message>
        <location line="+460"/>
        <source> · PH: %1</source>
        <translation> · PH: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: low Q (%1)</source>
        <translation> · PH: Q baixa (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: outside region</source>
        <translation> · PH: fora da região</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: no trace</source>
        <translation> · PH: sem cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: not aligned</source>
        <translation> · PH: não alinhada</translation>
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
        <translation>Ainda não há sequência consenso. Abra e alinhe leituras primeiro.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No restriction enzymes loaded in the database.</source>
        <translation>Nenhuma enzima de restrição carregada no banco de dados.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>None of the loaded enzymes cuts the consensus sequence.</source>
        <translation>Nenhuma das enzimas carregadas corta a sequência consenso.</translation>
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
        <translation>⛔ As sequências abaixo não estão no contig (identidade &lt; %1%)</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>CONTIG (Auto):</source>
        <translation>CONTIG (auto):</translation>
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
        <translation>ANOTAÇÕES:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PRIMERS:</source>
        <translation>PRIMERS:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>ORFs (ref):</source>
        <translation>ORFs (ref.):</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ORFs (cons):</source>
        <translation>ORFs (cons.):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ORF %1 %2%3:</source>
        <translation>ORF %1 %2%3:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>not aligned</source>
        <translation>não alinhada</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Not aligned to the reference (placed without gaps at its start)</source>
        <translation>Não alinhada à referência (colocada sem lacunas no seu início)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Identity %1%%2</source>
        <translation>Identidade %1%%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, reverse complement</source>
        <translation>, complemento reverso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not included in the contig</source>
        <translation>Não incluída no contig</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 bases beyond the reference end were clipped</source>
        <translation>%1 bases além do fim da referência foram aparadas</translation>
    </message>
    <message>
        <location line="+289"/>
        <source>Copy Selection as Image</source>
        <translation>Copiar a seleção como imagem</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is too large to copy as an image at this zoom level.
Zoom out or select fewer columns and try again.</source>
        <translation>A seleção é grande demais para copiar como imagem com este zoom.
Reduza o zoom ou selecione menos colunas e tente de novo.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Select Feature</source>
        <translation>Selecionar anotação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Feature Sequence</source>
        <translation>📋 Copiar a sequência da anotação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧪 Translate Feature</source>
        <translation>🧪 Traduzir a anotação</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>▭ Select Whole Sequence (Ctrl+A)</source>
        <translation>▭ Selecionar a sequência inteira (Ctrl+A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Copy Sequence (Ctrl+C)</source>
        <translation>📋 Copiar sequência (Ctrl+C)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Copiar a seleção como imagem</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Exportar a seleção como PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Exportar a seleção como PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Send to NCBI BLASTp</source>
        <translation>🔍 Enviar ao NCBI BLASTp</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔍 Send to NCBI BLASTn</source>
        <translation>🔍 Enviar ao NCBI BLASTn</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📊 Sequence &amp;&amp; Protein Properties</source>
        <translation>📊 Propriedades da sequência e da proteína</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Projetar primers...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔊 Read Sequence Aloud</source>
        <translation>🔊 Ler a sequência em voz alta</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🔇 Stop Reading</source>
        <translation>🔇 Parar a leitura</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🎙 Voice</source>
        <translation>🎙 Voz</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>⏱ Speech Speed</source>
        <translation>⏱ Velocidade da fala</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (muito lenta)</translation>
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
        <translation>1.5x (mais rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (muito rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (dobro)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 Relatório PDF / imprimir...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Exportar GenBank com anotações (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>👁 Hide Restriction Sites</source>
        <translation>👁 Ocultar sítios de restrição</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>👁 Show Restriction Sites</source>
        <translation>👁 Mostrar sítios de restrição</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Select Enzymes to Display...</source>
        <translation>⚙ Escolher as enzimas exibidas...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Gel virtual...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✂️ Trim Vector Primers (M13/T7/SP6)</source>
        <translation>✂️ Aparar primers do vetor (M13/T7/SP6)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🔄 Revert to Forward Strand</source>
        <translation>🔄 Voltar à fita direta</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔄 Convert to Reverse Complement</source>
        <translation>🔄 Converter em complemento reverso</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>❌ Delete Track</source>
        <translation>❌ Excluir trilha</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>%1%2%3 (%4 strand), %5 bp</source>
        <translation>%1%2%3 (fita %4), %5 bp</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>feature %1</source>
        <translation>anotação %1</translation>
    </message>
    <message>
        <location line="+230"/>
        <source>5&apos;-%1-3&apos; (%2 nt)</source>
        <translation>5&apos;-%1-3&apos; (%2 nt)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 %2..%3, %4 strand</source>
        <translation>%1 %2..%3, fita %4</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exact match</source>
        <translation>Correspondência exata</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n mismatch(es)</source>
        <translation>
            <numerusform>%n incompatibilidade</numerusform>
            <numerusform>%n incompatibilidades</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</source>
        <translation>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</translation>
    </message>
    <message>
        <location line="+114"/>
        <source>ORF %1 on the reference
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 na referência
%2..%3 (fita %4)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ORF %1 on the consensus
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>ORF %1 no consenso
%2..%3 (fita %4)
%5 aa%6, %7 kDa</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>, partial (no stop codon before the end)</source>
        <translation>, parcial (sem códon de parada antes do fim)</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Enter a position, a column (c1234) or a feature name.</source>
        <translation>Informe uma posição, uma coluna (c1234) ou o nome de uma anotação.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Column %1 is outside the alignment (1–%2).</source>
        <translation>A coluna %1 está fora do alinhamento (1–%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Position %1 is outside the reference (1–%2).</source>
        <translation>A posição %1 está fora da referência (1–%2).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position %1 is outside the consensus (1–%2).</source>
        <translation>A posição %1 está fora do consenso (1–%2).</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>«%1» is neither a position nor a feature of the reference.</source>
        <translation>«%1» não é uma posição nem uma anotação da referência.</translation>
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
        <translation>Marcador adicionado: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Bookmark removed: %1</source>
        <translation>Marcador removido: %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Select a range (or point at a column) to set a bookmark</source>
        <translation>Selecione um trecho (ou aponte para uma coluna) para colocar um marcador</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>No bookmark here</source>
        <translation>Não há marcador aqui</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bookmark Note</source>
        <translation>Nota do marcador</translation>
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
        <translation>Nenhum marcador</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1 of %2 reads have no quality values: Q20 written</source>
        <translation>%1 de %2 leituras não têm valores de qualidade: gravado Q20</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>The PDF file could not be opened for writing.</source>
        <translation>Não foi possível abrir o arquivo PDF para gravação.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The image would be %1 × %2 pixels; select fewer columns or zoom out.</source>
        <translation>A imagem teria %1 × %2 pixels; selecione menos colunas ou reduza o zoom.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not enough memory for the image.</source>
        <translation>Memória insuficiente para a imagem.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The PNG file could not be written.</source>
        <translation>Não foi possível gravar o arquivo PNG.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+37"/>
        <source>Export Selection as PDF</source>
        <translation>Exportar a seleção como PDF</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Export Selection as PNG (300 dpi)</source>
        <translation>Exportar a seleção como PNG (300 dpi)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File:</source>
        <translation>Arquivo:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the selected read (header rows and this read)</source>
        <translation>Só a leitura selecionada (linhas do cabeçalho e esta leitura)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Columns %1–%2</source>
        <translation>Colunas %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No selection: the whole alignment</source>
        <translation>Sem seleção: todo o alinhamento</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Export Selection as PNG</source>
        <translation>Exportar a seleção como PNG</translation>
    </message>
</context>
<context>
    <name>DifferencesTab</name>
    <message>
        <location filename="../differencestab.cpp" line="+45"/>
        <source>insertion</source>
        <translation>inserção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletion</source>
        <translation>deleção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ambiguous</source>
        <translation>ambíguo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no coverage</source>
        <translation>sem cobertura</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hide no-coverage</source>
        <translation>Ocultar sem cobertura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide the regions of the reference that no read covers</source>
        <translation>Ocultar as regiões da referência que nenhuma leitura cobre</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only in features</source>
        <translation>Só em anotações</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only differences inside the annotated features of the reference</source>
        <translation>Mostrar só as diferenças dentro das anotações da referência</translation>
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
        <translation>Copiar as linhas selecionadas (ou todas as exibidas) como texto separado por tabulações</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Load a reference sequence (🎯 Load Reference Sequence) to see where the consensus differs from it: substitutions, insertions, deletions, ambiguous bases and regions without reads.</source>
        <translation>Carregue uma sequência de referência (🎯 Carregar referência...) para ver onde o consenso difere dela: substituições, inserções, deleções, bases ambíguas e regiões sem leituras.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Position</source>
        <translation>Posição</translation>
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
        <translation>Profundidade</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support +</source>
        <translation>Suporte +</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support −</source>
        <translation>Suporte −</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Q média</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cons Q</source>
        <translation>Q cons.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Feature</source>
        <translation>Anotação</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Effect</source>
        <translation>Efeito</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in forward orientation that show the consensus allele</source>
        <translation>Leituras em orientação direta que mostram o alelo do consenso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in reverse orientation that show the consensus allele</source>
        <translation>Leituras em orientação reversa que mostram o alelo do consenso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mean Phred quality of these bases (deletion: of the neighbouring bases)</source>
        <translation>Qualidade Phred média destas bases (deleção: das bases vizinhas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus quality (the weight of the call minus its strongest rival)</source>
        <translation>Qualidade do consenso (peso da base escolhida menos o do rival mais forte)</translation>
    </message>
    <message numerus="yes">
        <location line="+35"/>
        <source>%n difference(s)</source>
        <translation>
            <numerusform>%n diferença</numerusform>
            <numerusform>%n diferenças</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n uncovered region(s)</source>
        <translation>
            <numerusform>, %n região sem cobertura</numerusform>
            <numerusform>, %n regiões sem cobertura</numerusform>
        </translation>
    </message>
    <message>
        <location line="+53"/>
        <source> · %1 shown</source>
        <translation> · %1 exibidas</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+2"/>
        <source>Export Differences</source>
        <translation>Exportar diferenças</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>Não foi possível gravar o arquivo:
%1</translation>
    </message>
</context>
<context>
    <name>ExternalTools</name>
    <message>
        <location filename="../externaltools.cpp" line="+33"/>
        <source>bowtie2-align-s and bowtie2-build-s</source>
        <translation>bowtie2-align-s e bowtie2-build-s</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>primer3_core and its primer3_config folder</source>
        <translation>primer3_core e sua pasta primer3_config</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>version 2.%1 or later is needed — update minimap2</source>
        <translation>é necessária a versão 2.%1 ou posterior; atualize o minimap2</translation>
    </message>
    <message>
        <location line="+171"/>
        <location line="+22"/>
        <source>Could not read %1: %2</source>
        <translation>Não foi possível ler %1: %2</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Could not read %1</source>
        <translation>Não foi possível ler %1</translation>
    </message>
    <message>
        <location line="-146"/>
        <source>Could not replace %1 (is the program running?)</source>
        <translation>Não foi possível substituir %1 (o programa está em execução?)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not copy %1 to %2</source>
        <translation>Não foi possível copiar %1 para %2</translation>
    </message>
    <message>
        <location line="+162"/>
        <source>The downloaded archive does not contain %1.</source>
        <translation>O arquivo baixado não contém %1.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The downloaded archive does not contain the folder %1.</source>
        <translation>O arquivo baixado não contém a pasta %1.</translation>
    </message>
    <message>
        <location line="-177"/>
        <source>Could not create %1</source>
        <translation>Não foi possível criar %1</translation>
    </message>
    <message>
        <location line="+196"/>
        <source>No download is available for %1.</source>
        <translation>Não há download disponível para %1.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only https downloads are allowed.</source>
        <translation>Só são permitidos downloads por https.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data folder of ChromaZ is not available.</source>
        <translation>A pasta de dados do ChromaZ não está disponível.</translation>
    </message>
    <message>
        <location line="-45"/>
        <location line="+50"/>
        <source>Could not create a temporary folder: %1</source>
        <translation>Não foi possível criar uma pasta temporária: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Downloading %1 %2…</source>
        <translation>Baixando %1 %2…</translation>
    </message>
    <message>
        <location line="-185"/>
        <source>The download failed. Check the internet connection.
%1</source>
        <translation>O download falhou. Verifique a conexão com a Internet.
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). Download the package in a browser from %1 instead, unpack it and choose its folder with Browse.</source>
        <translation>O download precisa de curl.exe e tar.exe do Windows (Windows 10 versão 1803 ou posterior). Baixe o pacote no navegador a partir de %1, descompacte-o e escolha a pasta com «Procurar».</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The download needs the curl and tar programs of the system. Install them, or download the package in a browser from %1, unpack it and choose its folder with Browse.</source>
        <translation>O download precisa dos programas do sistema curl e tar. Instale-os ou baixe o pacote no navegador a partir de %1, descompacte-o e escolha a pasta com «Procurar».</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>The list of plugins could not be read: %1</source>
        <translation>Não foi possível ler a lista de plugins: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>unknown format — a newer version of ChromaZ is needed</source>
        <translation>formato desconhecido — é preciso uma versão mais nova do ChromaZ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bad release name</source>
        <translation>nome de versão inválido</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>no %1 package for this system</source>
        <translation>não há pacote do %1 para este sistema</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>bad entry for %1</source>
        <translation>entrada inválida para %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not in the list</source>
        <translation>%1 não está na lista</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Checking the downloaded file…</source>
        <translation>Verificando o arquivo baixado…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). Nothing was installed.</source>
        <translation>O arquivo baixado está corrompido ou não é o esperado (SHA-256 %1 em vez de %2). Nada foi instalado.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unpacking…</source>
        <translation>Descompactando…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not create a temporary folder.</source>
        <translation>Não foi possível criar uma pasta temporária.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not unpack the archive.
%1</source>
        <translation>Não foi possível descompactar o arquivo.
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
        <translation>O ChromaZ pode executar estes programas, mas não os inclui: são programas independentes de terceiros, com licenças próprias.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;home page&lt;/a&gt;&lt;/small&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;site&lt;/a&gt;&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Reset</source>
        <translation>Redefinir</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Procurar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder that contains %1</source>
        <translation>Escolher a pasta que contém: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the chosen folder and search the usual places again</source>
        <translation>Esquecer a pasta escolhida e voltar a procurar nos lugares habituais</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the ChromaZ data folder. Or choose the folder that contains %1 with Browse.</source>
        <translation>Compilado pelo projeto ChromaZ-plugins a partir das fontes sem modificações e descompactado na pasta de dados do ChromaZ. Ou escolha com «Procurar» a pasta que contém %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Compilado pelo projeto ChromaZ-plugins a partir das fontes sem modificações. Ou instale com o Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>⬇ Download %1...</source>
        <translation>⬇ Baixar %1...</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalar com o Homebrew: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Compilado pelo projeto ChromaZ-plugins a partir das fontes sem modificações. Ou instale com o gerenciador de pacotes: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>Instalar com o gerenciador de pacotes: &lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Download the %1 plugin for this system from the ChromaZ-plugins project and unpack it into
%2</source>
        <translation>Baixar o plugin %1 para este sistema do projeto ChromaZ-plugins e descompactá-lo em
%2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1 is needed for the selected alignment algorithm.&lt;/b&gt;</source>
        <translation>&lt;b&gt;%1 é necessário para o algoritmo de alinhamento escolhido.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Version %1: %2&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Versão %1: %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unknown</source>
        <translation>desconhecida</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Installed%1&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Instalado%1&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> — version %1</source>
        <translation> — versão %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Not found&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Não encontrado&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 not found</source>
        <translation>%1 não encontrado</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Folder with %1</source>
        <translation>Pasta com %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 not found in %2.</source>
        <translation>%1 não encontrado em %2.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Download %1</source>
        <translation>Baixar %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Download</source>
        <translation>Baixar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Downloading %1…</source>
        <translation>Baixando %1…</translation>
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
        <translation>Procurando o plugin %1 mais recente…</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Download %1 %2 (%3 MB)?</source>
        <translation>Baixar %1 %2 (%3 MB)?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From
%1

%2 is third-party software, not part of ChromaZ, licensed under %3. This build was made by the ChromaZ-plugins project from the unmodified sources, which are published in the same release. It will be put into
%4</source>
        <translation>De
%1

%2 é software de terceiros, não faz parte do ChromaZ e tem a licença %3. Esta compilação foi feita pelo projeto ChromaZ-plugins a partir das fontes sem modificações, publicadas na mesma versão. Ela será colocada em
%4</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>%1 %2 is installed in
%3</source>
        <translation>%1 %2 está instalado em
%3</translation>
    </message>
</context>
<context>
    <name>GelWidget</name>
    <message>
        <location filename="../virtualgel.cpp" line="+72"/>
        <source>Ladder</source>
        <translation>Marcador de peso</translation>
    </message>
</context>
<context>
    <name>LabCalcDialog</name>
    <message>
        <location filename="../labcalcdialog.cpp" line="+80"/>
        <source>Lab Calculators</source>
        <translation>Calculadoras de laboratório</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Sequence (optional): without it the mass is estimated from the length</source>
        <translation>Sequência (opcional): sem ela, a massa é estimada pelo comprimento</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sequence:</source>
        <translation>Sequência:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Used when no sequence is entered</source>
        <translation>Usado quando nenhuma sequência é informada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Length:</source>
        <translation>Comprimento:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Single-stranded DNA</source>
        <translation>DNA de fita simples</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Double-stranded DNA</source>
        <translation>DNA de fita dupla</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Single-stranded RNA</source>
        <translation>RNA de fita simples</translation>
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
        <translation>5&apos;-trifosfato (RNA transcrito)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only with a sequence; the estimate from the length assumes 5&apos;-phosphates</source>
        <translation>Só com sequência; a estimativa pelo comprimento supõe 5&apos;-fosfatos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5&apos; end:</source>
        <translation>Extremidade 5&apos;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ε260 by base composition (single strands)</source>
        <translation>ε260 pela composição de bases (fitas simples)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>38 µg per OD (ssDNA; Cavaluzzi &amp; Borer 2004)</source>
        <translation>38 µg por OD (DNA fs; Cavaluzzi &amp; Borer 2004)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)</source>
        <translation>Média: 50 / 33 / 40 µg por OD (DNA fd / DNA fs / RNA)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ε260 from the spec sheet</source>
        <translation>ε260 da ficha técnica</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ε260 from the oligonucleotide&apos;s spec sheet (nearest-neighbour values are not calculated here)</source>
        <translation>ε260 da ficha técnica do oligonucleotídeo (valores por vizinhos mais próximos não são calculados aqui)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ε260 from the spec sheet:</source>
        <translation>ε260 da ficha técnica:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>copies</source>
        <translation>cópias</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert:</source>
        <translation>Converter:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with 7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.</source>
        <translation>Massa: massas médias dos nucleosídeos monofosfato (como no Biopython e na tabela da Thermo Fisher «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-trifosfato: + 2·79.9799; fita dupla = as duas fitas; bases ambíguas — a média. Pelo comprimento: DNA fs 308.95·N + 18.02, DNA fd 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 pela composição (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA com 7.2·C e 9.9·U. 1 OD = 10⁶/ε nmol; cópias = ng·10⁻⁹·6.02214076·10²³ / M.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Amount &amp;&amp; Copies</source>
        <translation>Quantidade e cópias</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Insert : vector molar ratio</source>
        <translation>Razão molar inserto : vetor</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+30"/>
        <source>Vector:</source>
        <translation>Vetor:</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Vector length:</source>
        <translation>Comprimento do vetor:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Insert length:</source>
        <translation>Comprimento do inserto:</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+28"/>
        <source>Insert : vector:</source>
        <translation>Inserto : vetor:</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>ng insert = ng vector · (insert length / vector length) · (insert : vector). Use the amounts recommended for your ligase kit.</source>
        <translation>ng de inserto = ng de vetor · (comprimento do inserto / comprimento do vetor) · (inserto : vetor). Use as quantidades recomendadas para o seu kit de ligase.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ligation</source>
        <translation>Ligação</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fragment</source>
        <translation>Fragmento</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (bp)</source>
        <translation>Comprimento (bp)</translation>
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
        <translation>Vetor</translation>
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
        <translation>Volume (µl)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add Fragment</source>
        <translation>Adicionar fragmento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Remover</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the ratio. The defaults are editable numbers, not the recommendations of a particular kit.</source>
        <translation>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); cada inserto recebe a quantidade de vetor × a razão. Os valores padrão são números editáveis, não recomendações de um kit específico.</translation>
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
        <translation>Montagem</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>dsDNA (50 µg/ml per A260)</source>
        <translation>DNA fd (50 µg/ml por A260)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>RNA (40)</source>
        <translation>RNA (40)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ssDNA (33)</source>
        <translation>DNA fs (33)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>Outro</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33</source>
        <translation>A tabela de referência da Thermo Fisher dá 37 para DNA fs; o software NanoDrop usa 33</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Dilution factor:</source>
        <translation>Fator de diluição:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nucleic acid:</source>
        <translation>Ácido nucleico:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Factor:</source>
        <translation>Fator:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, ≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.</source>
        <translation>Concentração = A260 · fator · diluição (caminho de 1 cm). Pureza: 260/280 ≈ 1.8 — DNA puro, ≈ 2.0 — RNA; 260/230 costuma ser 2.0–2.2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Absorbance</source>
        <translation>Absorbância</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>C1 (stock)</source>
        <translation>C1 (estoque)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V1 (stock volume)</source>
        <translation>V1 (volume do estoque)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>C2 (final)</source>
        <translation>C2 (final)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V2 (final volume)</source>
        <translation>V2 (volume final)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Calculate:</source>
        <translation>Calcular:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.</source>
        <translation>C1·V1 = C2·V2: C1 e C2 nas mesmas unidades, V1 e V2 nas mesmas unidades.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Concentration:</source>
        <translation>Concentração:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume:</source>
        <translation>Volume:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight:</source>
        <translation>Peso molecular:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).</source>
        <translation>Massa a pesar: g = M (mol/l) · V (l) · MW (g/mol).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dilution &amp;&amp; Molarity</source>
        <translation>Diluição e molaridade</translation>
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
        <translation>E. coli: cerca de 8·10⁸ células/ml com OD600 = 1. O fator é aproximado e depende do espectrofotômetro e da cepa: calibre-o com contagens em placa.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>📋 Copy Results</source>
        <translation>📋 Copiar resultados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the results of this tab as tab-separated text</source>
        <translation>Copiar os resultados desta aba como texto separado por tabulações</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The sequence has characters that are not IUPAC nucleotide codes.</source>
        <translation>A sequência tem caracteres que não são códigos de nucleotídeos IUPAC.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length (from the sequence)</source>
        <translation>Comprimento (pela sequência)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Comprimento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight</source>
        <translation>Peso molecular</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> (estimate)</source>
        <translation> (estimativa)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ε260 by composition needs the sequence of a single strand; choose another OD260 method.</source>
        <translation>ε260 pela composição precisa da sequência de uma fita simples; escolha outro método de OD260.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>38 µg per OD applies to single-stranded DNA.</source>
        <translation>38 µg por OD se aplica a DNA de fita simples.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter ε260 from the spec sheet.</source>
        <translation>Informe ε260 da ficha técnica.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>For 100 µM, per OD260</source>
        <translation>Para 100 µM, por OD260</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Mass</source>
        <translation>Massa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Amount</source>
        <translation>Quantidade</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copies (molecules)</source>
        <translation>Cópias (moléculas)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Insert needed</source>
        <translation>Inserto necessário</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vector : insert by mass</source>
        <translation>Vetor : inserto em massa</translation>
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
        <translation>%1 pmol em %2 µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Total</source>
        <translation>Total</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark exactly one fragment as the vector.</source>
        <translation>Marque exatamente um fragmento como vetor.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Concentration</source>
        <translation>Concentração</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (≈ 1.8 pure DNA, ≈ 2.0 RNA)</source>
        <translation>  (≈ 1.8 DNA puro, ≈ 2.0 RNA)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (usually 2.0–2.2)</source>
        <translation>  (costuma ser 2.0–2.2)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fill in the other three values (the divisor must not be 0).</source>
        <translation>Preencha os outros três valores (o divisor não pode ser 0).</translation>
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
        <translation>Sobreposição (como CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Gotoh (Affine)</source>
        <translation>Gotoh (afim)</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../mainwindow.cpp" line="+3"/>
        <source>Seed &amp; Extend (BLAST-like)</source>
        <translation>Semente e extensão (como BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Banded DP</source>
        <translation>DP em banda</translation>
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
        <translation>Sobreposição (como CAP3, padrão para Sanger)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Affine-Gap Block (Gotoh)</source>
        <translation>Blocos com lacunas afins (Gotoh)</translation>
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
        <translation>Semente e extensão (como BLAST)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Banded DP (Global)</source>
        <translation>DP em banda (global)</translation>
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
        <translation>Bowtie 2 (referência)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>minimap2 (reference)</source>
        <translation>minimap2 (referência)</translation>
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
        <translation>ChromaZ — alinhamento Sanger e editor de contigs</translation>
    </message>
    <message>
        <location line="-1594"/>
        <source>Match %1 of %2</source>
        <translation>Correspondência %1 de %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>Nenhuma correspondência</translation>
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
        <translation>Alinhando…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment cancelled</source>
        <translation>Alinhamento cancelado</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> · alignment cancelled</source>
        <translation> · alinhamento cancelado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · alignment complete</source>
        <translation> · alinhamento concluído</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment complete</source>
        <translation>Alinhamento concluído</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Alignment complete: </source>
        <translation>Alinhamento concluído: </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Alignment failed</source>
        <translation>O alinhamento falhou</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment</source>
        <translation>Alinhamento</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Session autosaved</source>
        <translation>Sessão salva automaticamente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Autosave failed: </source>
        <translation>O salvamento automático falhou: </translation>
    </message>
    <message>
        <location line="+282"/>
        <source>📂 Open Sequencing Files...</source>
        <translation>📂 Abrir arquivos...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Load Reference Sequence...</source>
        <translation>🎯 Carregar referência...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT</source>
        <translation>Definir uma sequência de referência própria de FASTA/GenBank/SnapGene/TXT</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🗑 Clear Workspace</source>
        <translation>🗑 Limpar tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all loaded tracks and sequences, reset workspace</source>
        <translation>Remover todas as trilhas e sequências carregadas e redefinir a área de trabalho</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📁 Open Project (.ChromaZ)...</source>
        <translation>📁 Abrir projeto (.ChromaZ)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project (.ChromaZ)</source>
        <translation>💾 Salvar projeto (.ChromaZ)</translation>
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
        <translation>Nada foi exportado: não há sequência consenso ou não foi possível gravar o arquivo:
</translation>
    </message>
    <message>
        <location line="-1672"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 Exportar GenBank com anotações (.gbk)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖼 Export View PNG...</source>
        <translation>🖼 Exportar vista PNG...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View Image</source>
        <translation>Exportar imagem da vista</translation>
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
        <translation>Não foi possível exportar a vista (a imagem pode ser grande demais — reduza o zoom e tente de novo):
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧬 Export Aligned Reads (gapped FASTA)...</source>
        <translation>🧬 Exportar leituras alinhadas (FASTA com lacunas)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTA)...</source>
        <translation>📄 Exportar leituras (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTQ)...</source>
        <translation>📄 Exportar leituras (FASTQ)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Consensus (FASTQ)...</source>
        <translation>📄 Exportar consenso (FASTQ)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The consensus without gaps, with the quality of each base (quality-weighted consensus)</source>
        <translation>O consenso sem lacunas, com a qualidade de cada base (consenso ponderado pela qualidade)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📈 Export Edited Trace (SCF)...</source>
        <translation>📈 Exportar cromatograma editado (SCF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected read (or all reads into a folder) as SCF v3 with the edits and trimming</source>
        <translation>A leitura selecionada (ou todas as leituras para uma pasta) como SCF v3 com as edições e a aparagem</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 Exportar a seleção como PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected columns (or the whole alignment) as a vector PDF</source>
        <translation>As colunas selecionadas (ou todo o alinhamento) como PDF vetorial</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 Exportar a seleção como PNG (300 dpi)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 Relatório PDF / imprimir...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>❌ Exit</source>
        <translation>❌ Sair</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↩ Undo</source>
        <translation>↩ Desfazer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>↪ Redo</source>
        <translation>↪ Refazer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📋 Copy Sequence</source>
        <translation>📋 Copiar sequência</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>▭ Select Whole Sequence</source>
        <translation>▭ Selecionar a sequência inteira</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select the whole read, consensus or reference with the selection (without a selection, the consensus)</source>
        <translation>Selecionar inteira a leitura, o consenso ou a referência com a seleção (sem seleção, o consenso)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 Copiar a seleção como imagem</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Find Sequence...</source>
        <translation>🔍 Buscar sequência...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>◀ Find</source>
        <translation>◀ Buscar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find previous occurrence</source>
        <translation>Buscar a ocorrência anterior</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match IUPAC codes</source>
        <translation>Considerar códigos IUPAC</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Codes such as R, Y or N in the query match the bases they stand for</source>
        <translation>Códigos como R, Y ou N na busca correspondem às bases que representam</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein (translated)</source>
        <translation>Proteína (traduzida)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)</source>
        <translation>Buscar uma sequência de aminoácidos nos seis quadros da referência e do consenso (X — qualquer aminoácido)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mismatches: %1</source>
        <translation>Incompatibilidades: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>⤵ Go to...</source>
        <translation>⤵ Ir para...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)</source>
        <translation>Ir para uma posição da referência (ou do consenso), uma coluna (c1234) ou uma anotação (Ctrl+G)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔖 Bookmark</source>
        <translation>🔖 Marcador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)</source>
        <translation>Colocar ou remover um marcador na seleção ou na coluna sob o cursor (Ctrl+B)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📝 Edit Bookmark Note...</source>
        <translation>📝 Editar nota do marcador...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next Bookmark</source>
        <translation>Próximo marcador</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Previous Bookmark</source>
        <translation>Marcador anterior</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔖 Bookmarks Tab</source>
        <translation>🔖 Aba Marcadores</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find ▶</source>
        <translation>Buscar ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next occurrence</source>
        <translation>Buscar a próxima ocorrência</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SNP ▶</source>
        <translation>SNP ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to next Single Nucleotide Polymorphism</source>
        <translation>Ir para o próximo polimorfismo de nucleotídeo único</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>◀ SNP</source>
        <translation>◀ SNP</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to previous Single Nucleotide Polymorphism</source>
        <translation>Ir para o polimorfismo de nucleotídeo único anterior</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔵 Point Heteroplasmy (Double Peaks)</source>
        <translation>🔵 Heteroplasmia pontual (picos duplos)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🔵 Heteroplasmy</source>
        <translation>🔵 Heteroplasmia</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan (PHFinder method); the arrow opens settings and the report</source>
        <translation>Encontrar picos duplos (heteroplasmia pontual) nos cromatogramas e marcá-los em ciano (método PHFinder); a seta abre as configurações e o relatório</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Heteroplasmy: double peaks in %n column(s)</source>
        <translation>
            <numerusform>Heteroplasmia: picos duplos em %n coluna</numerusform>
            <numerusform>Heteroplasmia: picos duplos em %n colunas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Heteroplasmy Settings...</source>
        <translation>⚙ Configurações de heteroplasmia...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Detection thresholds (MR, SR, AQ) and the reference region to analyse</source>
        <translation>Limiares de detecção (MR, SR, AQ) e a região da referência analisada</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Heteroplasmy Report...</source>
        <translation>📋 Relatório de heteroplasmia...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Table of double peaks per read, with TSV export</source>
        <translation>Tabela de picos duplos por leitura, com exportação para TSV</translation>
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
        <translation>✂ Aparar por qualidade</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>⚙ Trim Settings...</source>
        <translation>⚙ Configurações de aparagem...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How «Trim Low Quality» trims read ends; trimming of reads when loading</source>
        <translation>Como «Aparar por qualidade» apara as extremidades das leituras; aparagem das leituras ao carregar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Vector Primers</source>
        <translation>✂ Aparar primers</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends</source>
        <translation>Aparar das extremidades das leituras os primers exibidos na biblioteca (M13, T7, SP6, pGEX…)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍+ Bases</source>
        <translation>🔍+ Largura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase nucleotide base width spacing</source>
        <translation>Aumentar a largura das bases</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍- Bases</source>
        <translation>🔍- Largura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease nucleotide base width spacing</source>
        <translation>Diminuir a largura das bases</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📈+ Peaks</source>
        <translation>📈+ Picos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase chromatogram peak height amplitude</source>
        <translation>Aumentar a altura dos picos do cromatograma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📉- Peaks</source>
        <translation>📉- Picos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease chromatogram peak height amplitude</source>
        <translation>Diminuir a altura dos picos do cromatograma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕+ Row Height</source>
        <translation>↕+ Linhas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase the vertical row height of each track</source>
        <translation>Aumentar a altura da linha de cada trilha</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕- Row Height</source>
        <translation>↕- Linhas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease the vertical row height of each track</source>
        <translation>Diminuir a altura da linha de cada trilha</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔄 Reset Zoom</source>
        <translation>🔄 Redefinir zoom</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset peak height, row height, and horizontal spacing to defaults</source>
        <translation>Redefinir a altura dos picos, a altura das linhas e a largura das bases</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔤 Bases Only</source>
        <translation>🔤 Só bases</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide the chromatograms and show only the base letters; press again to show them</source>
        <translation>Ocultar os cromatogramas e mostrar apenas as letras das bases; clique novamente para mostrá-los</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>🏷 Features</source>
        <translation>🏷 Anotações</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+1531"/>
        <source>📋 Differences</source>
        <translation>📋 Diferenças</translation>
    </message>
    <message>
        <location line="-1529"/>
        <source>📋 Export Differences TSV...</source>
        <translation>📋 Exportar diferenças (TSV)...</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+318"/>
        <location line="+1209"/>
        <source>🎯 Primers</source>
        <translation>🎯 Primers</translation>
    </message>
    <message>
        <location line="-1524"/>
        <source>Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)</source>
        <translation>Mostrar ou ocultar os sítios de ligação dos primers da biblioteca (na referência ou, sem ela, no consenso)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎯 Primers Tab</source>
        <translation>🎯 Aba Primers</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📥 Import Primers FASTA...</source>
        <translation>📥 Importar primers (FASTA)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Condições de Tm...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Salt and primer concentrations for the nearest-neighbor Tm</source>
        <translation>Concentrações de sal e de primer para a Tm por vizinhos mais próximos</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 Projetar primers...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design PCR or sequencing primers for the selection, or check library primers, with Primer3 (a separate program: Alignment → External Tools)</source>
        <translation>Projetar primers de PCR ou de sequenciamento para a seleção, ou verificar primers da biblioteca, com o Primer3 (um programa à parte: Alinhamento → Programas externos)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Sequencing Primers for Weak Regions...</source>
        <translation>🛠 Primers para regiões fracas...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design sequencing primers (Primer3) to cover the consensus regions read by fewer than 2 reads or with a mean quality below Q20</source>
        <translation>Projetar primers de sequenciamento (Primer3) que cubram as regiões do consenso lidas por menos de 2 leituras ou com qualidade média abaixo de Q20</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧮 Calculators</source>
        <translation>🧮 Calculadoras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600 (the selected sequence is filled in)</source>
        <translation>Calculadoras de laboratório: quantidade e cópias de ácido nucleico, ligação, montagem, absorbância, diluição e molaridade, OD600 (a sequência selecionada é preenchida)</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+283"/>
        <location line="+1225"/>
        <source>➡ ORFs</source>
        <translation>➡ ORFs</translation>
    </message>
    <message>
        <location line="-1506"/>
        <source>Show or hide the ORF arrows of the reference and the consensus (the letter rows ORF A and ORF B stay)</source>
        <translation>Mostrar ou ocultar as setas de ORF da referência e do consenso (as linhas de letras ORF A e ORF B continuam)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>➡ ORF Arrows (Ref)</source>
        <translation>➡ Setas de ORF (ref.)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>➡ ORF Arrows (Cons)</source>
        <translation>➡ Setas de ORF (cons.)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+1498"/>
        <source>🌳 Tree</source>
        <translation>🌳 Árvore</translation>
    </message>
    <message>
        <location line="-1497"/>
        <source>Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel</source>
        <translation>Árvore filogenética das leituras do contig (Neighbor-Joining ou UPGMA) no painel de análise</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>➡ ORFs Tab</source>
        <translation>➡ Aba ORFs</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Min ORF Length...</source>
        <translation>Comprimento mínimo de ORF...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Minimum ORF Length</source>
        <translation>Comprimento mínimo de ORF</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shortest ORF to list and draw (amino acids):</source>
        <translation>ORF mais curta a listar e desenhar (aminoácidos):</translation>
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
        <translation>✂ Sítios de corte</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>⚙ Select Enzymes...</source>
        <translation>⚙ Escolher enzimas...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose which restriction enzymes to show or hide</source>
        <translation>Escolher quais enzimas de restrição exibir</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>IUPAC Ambiguity</source>
        <translation>Códigos IUPAC</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Quality-weighted</source>
        <translation>Ponderado pela qualidade</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read bases vote with their Phred quality; close calls become N (like CAP3)</source>
        <translation>As bases das leituras votam com sua qualidade Phred; casos apertados viram N (como no CAP3)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Majority</source>
        <translation>Maioria</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Each read base is one vote</source>
        <translation>Cada base de leitura é um voto</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🔄 Auto RC</source>
        <translation>🔄 Auto-RC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically orient complementary reads to match reference strand</source>
        <translation>Orientar automaticamente as leituras complementares pela fita da referência</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>✖ Remove Reference (Auto Contig)</source>
        <translation>✖ Remover referência (contig automático)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✖ Remove Reference</source>
        <translation>✖ Remover referência</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧩 Split into Contigs</source>
        <translation>🧩 Dividir em contigs</translation>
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
        <translation>Bowtie 2, minimap2 e Primer3: estado, local e como instalá-los</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>🌐 BLASTn</source>
        <translation>🌐 BLASTn</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send selected region to NCBI BLASTn in web browser</source>
        <translation>Enviar a região selecionada ao NCBI BLASTn no navegador</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📊 Properties</source>
        <translation>📊 Propriedades</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity</source>
        <translation>Mostrar o perfil de GC, a Tm estimada, o peso molecular e a hidrofobicidade de Kyte-Doolittle</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔊 Read Aloud</source>
        <translation>🔊 Ler em voz alta</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔇 Stop</source>
        <translation>🔇 Parar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project As...</source>
        <translation>💾 Salvar projeto como...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 Gel virtual...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Simulate an agarose gel of the consensus digested with the selected restriction enzymes</source>
        <translation>Simular um gel de agarose do consenso digerido com as enzimas de restrição escolhidas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⌨ Command-line options...</source>
        <translation>⌨ Opções de linha de comando...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ℹ About ChromaZ...</source>
        <translation>ℹ Sobre o ChromaZ...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Qt...</source>
        <translation>Sobre o Qt...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;File</source>
        <translation>&amp;Arquivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🕘 Open Recent</source>
        <translation>🕘 Recentes</translation>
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
        <translation>🔧 Opções de busca</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;View</source>
        <translation>E&amp;xibir</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>☰ Header Rows</source>
        <translation>☰ Linhas do cabeçalho</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;Alignment</source>
        <translation>A&amp;linhamento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧬 Algorithm</source>
        <translation>🧬 Algoritmo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚙ minimap2 Preset</source>
        <translation>⚙ Predefinição do minimap2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚖ Consensus</source>
        <translation>⚖ Consenso</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Analysis</source>
        <translation>A&amp;nálise</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>&amp;Speech</source>
        <translation>&amp;Fala</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎙 Select Voice</source>
        <translation>🎙 Escolher voz</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⏱ Speed Presets</source>
        <translation>⏱ Velocidade</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x (muito lenta)</translation>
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
        <translation>1.5x (mais rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x (muito rápida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x (dobro)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&amp;Help</source>
        <translation>Aj&amp;uda</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>🌐 Language</source>
        <translation>🌐 Idioma</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System default (%1)</source>
        <translation>Padrão do sistema (%1)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The new language of the interface is used after ChromaZ is restarted.</source>
        <translation>O novo idioma da interface será usado depois que o ChromaZ for reiniciado.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>File &amp; Project</source>
        <translation>Arquivo e projeto</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Export the consensus, the alignment, the reads, traces, images and tables</source>
        <translation>Exportar o consenso, o alinhamento, as leituras, os cromatogramas, as imagens e as tabelas</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language of the interface (the new language is used after a restart)</source>
        <translation>Idioma da interface (o novo idioma é usado após reiniciar)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment &amp; Assembly</source>
        <translation>Alinhamento e montagem</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Algo: </source>
        <translation> Algoritmo: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select pairwise alignment algorithm</source>
        <translation>Escolher o algoritmo de alinhamento par a par</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Preset: </source>
        <translation> Predef.: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads</source>
        <translation>Predefinição do minimap2 (-x): map-ont serve para leituras Sanger e Nanopore</translation>
    </message>
    <message>
        <location line="+17"/>
        <source> Min Id%: </source>
        <translation> Id% mín.: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum identity threshold to include read into contig</source>
        <translation>Identidade mínima para incluir uma leitura no contig</translation>
    </message>
    <message>
        <location line="+16"/>
        <source> Code: </source>
        <translation> Código: </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Genetic Code Translation Table</source>
        <translation>Tabela do código genético para tradução</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Standard</source>
        <translation>Padrão</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vertebrate Mito</source>
        <translation>Mito. de vertebrados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bacterial/Plastid</source>
        <translation>Bactérias/plastídios</translation>
    </message>
    <message>
        <location line="+9"/>
        <source> Refine: </source>
        <translation> Rodadas: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)</source>
        <translation>Rodadas de refinamento do consenso: realinhar todas as leituras ao consenso da rodada anterior (0 = desligado)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source> Threads: </source>
        <translation> Threads: </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Worker threads for read alignment (auto = number of CPU cores)</source>
        <translation>Threads para alinhar as leituras (auto = número de núcleos da CPU)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>View &amp; Zoom</source>
        <translation>Vista e zoom</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Edit &amp; Navigation</source>
        <translation>Edição e navegação</translation>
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
        <translation>Opções de busca: códigos IUPAC, incompatibilidades, proteína</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Analysis &amp; Tools</source>
        <translation>Análise e ferramentas</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Results &amp; Annotations</source>
        <translation>Resultados e anotações</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Text-to-Speech Controls</source>
        <translation>Leitura em voz alta</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Load Reference Sequence</source>
        <translation>Carregar sequência de referência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Text (*.txt);;All Files (*)</source>
        <translation>Arquivos de sequência (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Texto (*.txt);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+5"/>
        <source>Load Reference</source>
        <translation>Carregar referência</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not extract a valid sequence from the selected file.</source>
        <translation>Não foi possível extrair uma sequência válida do arquivo selecionado.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not read the reference file:
</source>
        <translation>Não foi possível ler o arquivo de referência:
</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The reference is %1 bp long; ChromaZ supports references up to %2 bp.</source>
        <translation>A referência tem %1 bp; o ChromaZ suporta referências de até %2 bp.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Reference loaded: %1 (%2 bp%3%4%5)</source>
        <translation>Referência carregada: %1 (%2 bp%3%4%5)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, circular</source>
        <translation>, circular</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, %1 features</source>
        <translation>, %1 anotações</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>, %n primer(s) added to the library</source>
        <translation>
            <numerusform>, %n primer adicionado à biblioteca</numerusform>
            <numerusform>, %n primers adicionados à biblioteca</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear Workspace</source>
        <translation>Limpar área de trabalho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Are you sure you want to remove all loaded tracks and reset the alignment view?</source>
        <translation>Tem certeza de que quer remover todas as trilhas carregadas e redefinir a vista do alinhamento?</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>About ChromaZ</source>
        <translation>Sobre o ChromaZ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger Chromatogram Alignment &amp; Contig Editor&lt;/b&gt;&lt;/p&gt;&lt;p&gt;High-performance cross-platform application for Sanger trace inspection, contig assembly, restriction mapping, and sequence analysis.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Author:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Released under the MIT License.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Built with &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, see Help → About Qt).&lt;/p&gt;&lt;p&gt;Restriction enzyme data: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, a free and independent resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs that ChromaZ only runs; they are not part of ChromaZ.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Alinhamento de cromatogramas Sanger e editor de contigs&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Aplicativo multiplataforma de alto desempenho para inspecionar cromatogramas Sanger, montar contigs, fazer mapas de restrição e analisar sequências.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Autor:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Distribuído sob a licença MIT.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Feito com &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, veja Ajuda → Sobre o Qt).&lt;/p&gt;&lt;p&gt;Dados de enzimas de restrição: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, um recurso livre e independente; os dados do REBASE não são cobrados (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Heteroplasmia pontual: o método do PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) e Primer3 (GPL-2.0-or-later) são programas à parte que o ChromaZ apenas executa; eles não fazem parte do ChromaZ.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Third-Party Licenses...</source>
        <translation>Licenças de terceiros...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The third-party notices could not be read.</source>
        <translation>Não foi possível ler os avisos de terceiros.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Third-Party Licenses</source>
        <translation>Licenças de terceiros</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open Sequencing / Alignment Files</source>
        <translation>Abrir arquivos de sequenciamento / alinhamento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)</source>
        <translation>Todos os arquivos suportados (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Texto (*.txt);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>%1 (unsupported format)</source>
        <translation>%1 (formato não suportado)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Files</source>
        <translation>Abrir arquivos</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not load:
%1</source>
        <translation>Não foi possível carregar:
%1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Project</source>
        <translation>Abrir projeto</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:
%1</source>
        <translation>Não foi possível carregar o projeto. O arquivo pode estar ilegível, corrompido ou não ser um projeto do ChromaZ:
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open ChromaZ Project</source>
        <translation>Abrir projeto do ChromaZ</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+24"/>
        <source>ChromaZ Project (*.ChromaZ)</source>
        <translation>Projeto do ChromaZ (*.ChromaZ)</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Save Project</source>
        <translation>Salvar projeto</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be saved to:
%1

%2</source>
        <translation>Não foi possível salvar o projeto em:
%1

%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save ChromaZ Project</source>
        <translation>Salvar projeto do ChromaZ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsaved changes</source>
        <translation>Alterações não salvas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The workspace has unsaved changes. Save the project before continuing?</source>
        <translation>A área de trabalho tem alterações não salvas. Salvar o projeto antes de continuar?</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Clear list</source>
        <translation>Limpar lista</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Recent</source>
        <translation>Recentes</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file no longer exists:
%1</source>
        <translation>O arquivo não existe mais:
%1</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+40"/>
        <location line="+3"/>
        <source>Restore session</source>
        <translation>Restaurar sessão</translation>
    </message>
    <message>
        <location line="-41"/>
        <source>An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).
Restore it?</source>
        <translation>Foi encontrada uma sessão salva automaticamente de %1 (o ChromaZ pode ter fechado inesperadamente).
Restaurá-la?</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).
Restore them?</source>
        <translation>
            <numerusform>Foi encontrada uma sessão salva automaticamente de %n janela de %1 (o ChromaZ pode ter fechado inesperadamente).
Restaurá-la?</numerusform>
            <numerusform>Foram encontradas sessões salvas automaticamente de %n janelas de %1 (o ChromaZ pode ter fechado inesperadamente).
Restaurá-las?</numerusform>
        </translation>
    </message>
    <message>
        <location line="+38"/>
        <source>The autosaved session could not be loaded. The file was kept as:
%1</source>
        <translation>Não foi possível carregar a sessão salva automaticamente. O arquivo foi guardado como:
%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The autosaved session could not be loaded. The file was left in place:
%1</source>
        <translation>Não foi possível carregar a sessão salva automaticamente. O arquivo foi deixado no lugar:
%1</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>Move the %n read(s) below the red line into new windows: they are assembled into contigs (Min Id%), one window per contig; reads that join no contig go to one more window</source>
        <translation>
            <numerusform>Mover a %n leitura abaixo da linha vermelha para novas janelas: as leituras são montadas em contigs (Min Id%), uma janela por contig; as que não entram em nenhum contig vão para mais uma janela</numerusform>
            <numerusform>Mover as %n leituras abaixo da linha vermelha para novas janelas: elas são montadas em contigs (Min Id%), uma janela por contig; as que não entram em nenhum contig vão para mais uma janela</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+35"/>
        <source>All reads are in the contig: nothing to split</source>
        <translation>Todas as leituras estão no contig: nada a dividir</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Wait until the alignment is finished</source>
        <translation>Aguarde o fim do alinhamento</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Assembling contigs from the reads below the line…</source>
        <translation>Montando contigs com as leituras abaixo da linha…</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+26"/>
        <source>Split into Contigs</source>
        <translation>Dividir em contigs</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Splitting cancelled</source>
        <translation>Divisão cancelada</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The reads below the line form no contig at Min Id% = %1%</source>
        <translation>As leituras abaixo da linha não formam nenhum contig com Min Id% = %1%</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Contig %1</source>
        <translation>Contig %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unassembled reads</source>
        <translation>Leituras não montadas</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n read(s) form no contig: moved to a new window</source>
        <translation>
            <numerusform>%n leitura não forma nenhum contig: movida para uma nova janela</numerusform>
            <numerusform>%n leituras não formam nenhum contig: movidas para uma nova janela</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n new contig window(s)</source>
        <translation>
            <numerusform>%n nova janela de contig</numerusform>
            <numerusform>%n novas janelas de contig</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n read(s) joined no contig</source>
        <translation>
            <numerusform>; %n leitura não entrou em nenhum contig</numerusform>
            <numerusform>; %n leituras não entraram em nenhum contig</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Show or hide the annotations (features) of the reference</source>
        <translation>Mostrar ou ocultar as anotações da referência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features</source>
        <translation>A referência não tem anotações: carregue uma referência GenBank (.gb, .gbk) para ver as anotações</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Differences of the consensus from the reference (the arrow exports them as TSV)</source>
        <translation>Diferenças do consenso em relação à referência (a seta as exporta como TSV)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to see differences</source>
        <translation>Carregue uma sequência de referência para ver as diferenças</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+264"/>
        <source>No alignment</source>
        <translation>Sem alinhamento</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q&lt;20): %7</source>
        <translation>Colunas: %1   |   Cobertas: %2 (%3%)   |   Prof. média: %4   |   Prof. máx.: %5   |   Prof. ≥ 2: %6%   |   Colunas Q&lt;20: %7</translation>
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
        <translation>Primers para regiões fracas</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>There is no consensus yet: open and align reads first.</source>
        <translation>Ainda não há consenso: abra e alinhe leituras primeiro.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Every consensus base is read by at least 2 reads with a mean quality of Q20 or more.</source>
        <translation>Cada base do consenso é lida por pelo menos 2 leituras com qualidade média de Q20 ou mais.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>%n weak region(s) (%1 bp): press «Design» for sequencing primers</source>
        <translation>
            <numerusform>%n região fraca (%1 bp): pressione «Projetar» para obter primers de sequenciamento</numerusform>
            <numerusform>%n regiões fracas (%1 bp): pressione «Projetar» para obter primers de sequenciamento</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tm Conditions</source>
        <translation>Condições de Tm</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties».</source>
        <translation>Tm por vizinhos mais próximos (SantaLucia 1998) dos primers da biblioteca e da seleção em «Propriedades».</translation>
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
        <translation>Primer:</translation>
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
        <translation>Ir para</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>position in the reference, c1234 or a feature name</source>
        <translation>posição na referência, c1234 ou nome de uma anotação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>position in the consensus or c1234 (column)</source>
        <translation>posição no consenso ou c1234 (coluna)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Go to:</source>
        <translation>Ir para:</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+1"/>
        <location line="+4"/>
        <location line="+1"/>
        <source>Export Aligned Reads</source>
        <translation>Exportar leituras alinhadas</translation>
    </message>
    <message>
        <location line="-6"/>
        <location line="+11"/>
        <location line="+23"/>
        <source>There are no reads to export.</source>
        <translation>Não há leituras para exportar.</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Include the %1 reads excluded from the contig?</source>
        <translation>Incluir as %1 leituras excluídas do contig?</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>The file could not be written:
</source>
        <translation>Não foi possível gravar o arquivo:
</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Aligned reads written: </source>
        <translation>Leituras alinhadas gravadas: </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <location line="+3"/>
        <location line="+5"/>
        <source>Export Reads</source>
        <translation>Exportar leituras</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>As aligned (reverse reads reverse-complemented)</source>
        <translation>Como alinhadas (leituras reversas em complemento reverso)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Original (as read)</source>
        <translation>Originais (como lidas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orientation of the reads:</source>
        <translation>Orientação das leituras:</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reads written: </source>
        <translation>Leituras gravadas: </translation>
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
        <translation>A leitura não tem dados de cromatograma ou não foi possível gravar o arquivo:
</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Folder for the edited traces of all reads (SCF)</source>
        <translation>Pasta para os cromatogramas editados de todas as leituras (SCF)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 of %2 reads written as SCF to %3</source>
        <translation>%1 de %2 leituras gravadas como SCF em %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott, error limit %1</source>
        <translation>Mott, limite de erro %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>bases below Phred %1</source>
        <translation>bases abaixo de Phred %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>; reads that would become shorter than %1 bases stay whole</source>
        <translation>; leituras que ficariam menores que %1 bases continuam inteiras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the low-quality ends of all reads now (%1).
The arrow opens Trim Settings.</source>
        <translation>Aparar agora as extremidades de baixa qualidade de todas as leituras (%1).
A seta abre as configurações de aparagem.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>⚖ Consensus: Majority</source>
        <translation>⚖ Por maioria</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>⚖ Consensus: Quality</source>
        <translation>⚖ Por qualidade</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: each read base is one vote (click to change)</source>
        <translation>Consenso: cada base de leitura é um voto (clique para mudar)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: read bases vote with their Phred quality (click to change)</source>
        <translation>Consenso: as bases das leituras votam com sua qualidade Phred (clique para mudar)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Analysis Panel</source>
        <translation>Painel de análise</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🗺 Coverage</source>
        <translation>🗺 Cobertura</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🛠 Design...</source>
        <translation>🛠 Projetar...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check with Primer3</source>
        <translation>🔍 Verificar com o Primer3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tm, GC, self-dimers, hairpin and 3&apos; end stability by Primer3 for the primers selected in this table (all primers when no row is selected); they are ticked in the «Design Primers» window</source>
        <translation>Tm, GC, autodímeros, grampo e estabilidade da extremidade 3&apos; calculados pelo Primer3 para os primers selecionados nesta tabela (todos quando nenhuma linha está selecionada); na janela «Projetar primers» eles ficam marcados</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>🔖 Bookmarks</source>
        <translation>🔖 Marcadores</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>🗂 Analysis Panel</source>
        <translation>🗂 Painel de análise</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show or hide the analysis panel at the bottom of the window</source>
        <translation>Mostrar ou ocultar o painel de análise na parte de baixo da janela</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Command-line options</source>
        <translation>Opções de linha de comando</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Find Sequence</source>
        <translation>Buscar sequência</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nucleotide query string:</source>
        <translation>Sequência de nucleotídeos a buscar:</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>minimap2 -x %1</source>
        <translation>minimap2 -x %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needs minimap2 2.%1 or later (installed: %2)</source>
        <translation>Precisa do minimap2 2.%1 ou posterior (instalado: %2)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Align the reads to the reference with %1 (external program)</source>
        <translation>Alinhar as leituras à referência com %1 (programa externo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to enable %1</source>
        <translation>Carregue uma sequência de referência para ativar %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Forget the loaded reference: build the contig from the reads again and re-align</source>
        <translation>Esquecer a referência carregada: montar de novo o contig a partir das leituras e realinhar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No reference is loaded: the contig is built from the reads</source>
        <translation>Nenhuma referência carregada: o contig é montado a partir das leituras</translation>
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
        <translation>Conjunto grande de leituras</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; contains %2 reads (%3 bases). Loading all of them needs about %4 of memory and makes the alignment slow.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; contém %2 leituras (%3 bases). Carregar todas precisa de cerca de %4 de memória e deixa o alinhamento lento.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reads to load:</source>
        <translation>Leituras a carregar:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Load All</source>
        <translation>Carregar todas</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A random sample (always the same for the same file), in the original order</source>
        <translation>Uma amostra aleatória (sempre a mesma para o mesmo arquivo), na ordem original</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The longest reads, in the original order</source>
        <translation>As leituras mais longas, na ordem original</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Random %1</source>
        <translation>Aleatórias: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Longest %1</source>
        <translation>Mais longas: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Turn on 🔵 Heteroplasmy to find double peaks</source>
        <translation>Ative 🔵 Heteroplasmia para encontrar picos duplos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks found with the current settings</source>
        <translation>Nenhum pico duplo encontrado com as configurações atuais</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Jump to the next double peak (point heteroplasmy)</source>
        <translation>Ir para o próximo pico duplo (heteroplasmia pontual)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to the previous double peak (point heteroplasmy)</source>
        <translation>Ir para o pico duplo anterior (heteroplasmia pontual)</translation>
    </message>
</context>
<context>
    <name>MiniMapWidget</name>
    <message>
        <location filename="../minimapwidget.cpp" line="+41"/>
        <source>No alignment</source>
        <translation>Sem alinhamento</translation>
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
        <translation>Coluna %1
Profundidade: %2
Phred médio: %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
GC (50-bp window): %1 %</source>
        <translation>
GC (janela de 50 bp): %1 %</translation>
    </message>
</context>
<context>
    <name>Minimap2</name>
    <message>
        <location filename="../minimap2.cpp" line="+84"/>
        <source>lr:hq — accurate long reads (Q20+)</source>
        <translation>lr:hq — leituras longas precisas (Q20+)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sr — short reads</source>
        <translation>sr — leituras curtas</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>minimap2 was not found.</source>
        <translation>O minimap2 não foi encontrado.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown minimap2 preset: %1</source>
        <translation>Predefinição do minimap2 desconhecida: %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not create a temporary folder for minimap2: %1</source>
        <translation>Não foi possível criar uma pasta temporária para o minimap2: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>minimap2: aligning reads</source>
        <translation>minimap2: alinhando leituras</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>minimap2 did not write its result (%1).</source>
        <translation>O minimap2 não gravou seu resultado (%1).</translation>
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
        <translation>Comprimento mín.:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortest ORF to list and to draw (amino acids, without the stop codon)</source>
        <translation>ORF mais curta a listar e desenhar (aminoácidos, sem o códon de parada)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Starts:</source>
        <translation> Inícios:</translation>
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
        <translation>Códons de início: ATG; ATG e os inícios alternativos do código genético (barra «Código»); ou qualquer códon após uma parada</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Protein</source>
        <translation>Copiar proteína</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the protein of the selected ORF</source>
        <translation>Copiar a proteína da ORF selecionada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy DNA</source>
        <translation>Copiar DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the DNA of the selected ORF (5&apos;→3&apos; on its strand)</source>
        <translation>Copiar o DNA da ORF selecionada (5&apos;→3&apos; na sua fita)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein Properties...</source>
        <translation>Propriedades da proteína...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass, composition and hydrophobicity of the selected ORF protein</source>
        <translation>Massa, composição e hidrofobicidade da proteína da ORF selecionada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export Proteins (FASTA)...</source>
        <translation>Exportar proteínas (FASTA)...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the proteins of all listed ORFs</source>
        <translation>Salvar as proteínas de todas as ORFs da lista</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sequence</source>
        <translation>Sequência</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Frame</source>
        <translation>Quadro</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start</source>
        <translation>Início</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>End</source>
        <translation>Fim</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Fita</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (aa)</source>
        <translation>Comprimento (aa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Partial</source>
        <translation>Parcial</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass (kDa)</source>
        <translation>Massa (kDa)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No stop codon before the end of the sequence</source>
        <translation>Sem códon de parada antes do fim da sequência</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Reference</source>
        <translation>Referência</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Contig</source>
        <translation>Contig</translation>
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
            <numerusform>  %n ORF na referência, %1 no consenso</numerusform>
            <numerusform>  %n ORFs na referência, %1 no consenso</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>  %n ORF(s) on the consensus</source>
        <translation>
            <numerusform>  %n ORF no consenso</numerusform>
            <numerusform>  %n ORFs no consenso</numerusform>
        </translation>
    </message>
    <message>
        <location line="+45"/>
        <location line="+2"/>
        <source>Export ORF Proteins</source>
        <translation>Exportar proteínas das ORFs</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>Não foi possível gravar o arquivo:
%1</translation>
    </message>
</context>
<context>
    <name>PhReportDialog</name>
    <message>
        <location filename="../heteroplasmydialogs.cpp" line="+27"/>
        <source>Double peak</source>
        <translation>Pico duplo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks</source>
        <translation>Sem picos duplos</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skipped: mean quality %1 &lt; %2</source>
        <translation>Ignorada: qualidade média %1 &lt; %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: no chromatogram</source>
        <translation>Ignorada: sem cromatograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: the read does not cover the region</source>
        <translation>Ignorada: a leitura não cobre a região</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not aligned yet</source>
        <translation>Ignorada: ainda não alinhada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not in the contig</source>
        <translation>Ignorada: não está no contig</translation>
    </message>
    <message>
        <location line="+116"/>
        <source>Point Heteroplasmy Report</source>
        <translation>Relatório de heteroplasmia pontual</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track</source>
        <translation>Trilha</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Fita</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref pos</source>
        <translation>Pos. ref.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Column</source>
        <translation>Coluna</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Read base</source>
        <translation>Pos. na leitura</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Called</source>
        <translation>Lida</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main</source>
        <translation>Principal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary</source>
        <translation>Secundária</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ratio %</source>
        <translation>Razão %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main height</source>
        <translation>Altura principal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary height</source>
        <translation>Altura secundária</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>Q média</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>Estado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Double-click a double peak to show it in the alignment</source>
        <translation>Clique duas vezes num pico duplo para vê-lo no alinhamento</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>💾 Export TSV...</source>
        <translation>💾 Exportar TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n double peak(s)</source>
        <translation>
            <numerusform>%n pico duplo</numerusform>
            <numerusform>%n picos duplos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source> in %1 of %n analysed read(s)</source>
        <translation>
            <numerusform> em %1 de %n leitura analisada</numerusform>
            <numerusform> em %1 de %n leituras analisadas</numerusform>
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
        <translation>, região %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region from %1</source>
        <translation>, região a partir de %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region up to %1</source>
        <translation>, região até %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Highlighting in the alignment is off (🔵 Heteroplasmy).</source>
        <translation> O destaque no alinhamento está desligado (🔵 Heteroplasmia).</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+6"/>
        <source>Export Heteroplasmy Report</source>
        <translation>Exportar relatório de heteroplasmia</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Tab-separated values (*.tsv);;All files (*)</source>
        <translation>Valores separados por tabulações (*.tsv);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not write %1: %2</source>
        <translation>Não foi possível gravar %1: %2</translation>
    </message>
</context>
<context>
    <name>PhSettingsDialog</name>
    <message>
        <location line="-185"/>
        <source>Point Heteroplasmy Settings</source>
        <translation>Configurações de heteroplasmia pontual</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find and highlight double peaks (point heteroplasmy)</source>
        <translation>Encontrar e destacar picos duplos (heteroplasmia pontual)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>MR: a base is reported when its secondary peak is at least this percentage of the main peak.</source>
        <translation>MR: uma base é relatada quando seu pico secundário é pelo menos esta porcentagem do pico principal.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Main ratio (MR):</source>
        <translation>Razão principal (MR):</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off.</source>
        <translation>SR: os picos secundários das três bases vizinhas de cada lado não podem passar de SR × o pico secundário, para que um pico duplo real se destaque do ruído de fundo. 100 desliga este filtro.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Secondary ratio (SR):</source>
        <translation>Razão secundária (SR):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AQ: reads whose mean Phred quality in the analysed region is lower are skipped (reads without quality values are always analysed). 0 turns this filter off.</source>
        <translation>AQ: leituras cuja qualidade Phred média na região analisada é menor são ignoradas (leituras sem valores de qualidade são sempre analisadas). 0 desliga este filtro.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum mean quality (AQ):</source>
        <translation>Qualidade média mínima (AQ):</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>start of each read</source>
        <translation>início de cada leitura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>First reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Primeira posição da referência a analisar (a partir de 1, sem contar lacunas); 0 — sem limite.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region from:</source>
        <translation>Região de:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>end of each read</source>
        <translation>fim de cada leitura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Last reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>Última posição da referência a analisar (a partir de 1, sem contar lacunas); 0 — sem limite.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region to:</source>
        <translation>Região até:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.</source>
        <translation>Método: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Padrões MR 20 %, SR 0.4, AQ 40. A região vale só para esta sessão.</translation>
    </message>
</context>
<context>
    <name>Primer3</name>
    <message>
        <location filename="../primer3.cpp" line="+302"/>
        <source>Primer3 (primer3_core and its primer3_config folder) was not found.</source>
        <translation>O Primer3 (primer3_core e sua pasta primer3_config) não foi encontrado.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Primer3 could not be started (%1): %2</source>
        <translation>Não foi possível iniciar o Primer3 (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Primer3 did not finish within %1 s.</source>
        <translation>O Primer3 não terminou em %1 s.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Primer3 stopped unexpectedly</source>
        <translation>O Primer3 parou inesperadamente</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 failed (exit code %1)</source>
        <translation>O Primer3 falhou (código de saída %1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 returned %1 of %2 results</source>
        <translation>O Primer3 retornou %1 de %2 resultados</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>the primer has no sequence</source>
        <translation>o primer não tem sequência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 checks primers of up to %1 nt</source>
        <translation>O Primer3 verifica primers de até %1 nt</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)</source>
        <translation>O Primer3 verifica só primers de A, C, G, T e N (sem outros códigos IUPAC)</translation>
    </message>
</context>
<context>
    <name>PrimerDesignDialog</name>
    <message>
        <location filename="../primerdesigndialog.cpp" line="+51"/>
        <source>Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ&apos;s Tm of the same primer.</source>
        <translation>Calculado pelo Primer3 (SantaLucia 1998, como no ChromaZ) com as concentrações de sal e de primer de «Condições de Tm»; o Primer3 também conta 0.6 mM de dNTPs, que se ligam ao Mg²⁺, por isso sua Tm costuma ser 1–2 °C menor que a Tm do mesmo primer no ChromaZ.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; well below the annealing temperature is safe.</source>
        <translation>Temperatura de fusão da estrutura prevista (valores *_TH do Primer3): quanto menor, melhor; bem abaixo da temperatura de anelamento é seguro.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Design Primers (Primer3)</source>
        <translation>Projetar primers (Primer3)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The consensus (bases below Q20 are avoided) or the loaded reference, without gaps</source>
        <translation>O consenso (bases abaixo de Q20 são evitadas) ou a referência carregada, sem lacunas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Template:</source>
        <translation>Molde:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PCR primers around the target</source>
        <translation>Primers de PCR ao redor do alvo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequencing primers to cover the target</source>
        <translation>Primers de sequenciamento que cobrem o alvo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check library primers</source>
        <translation>Verificar primers da biblioteca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Task:</source>
        <translation>Tarefa:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>e.g. 120-480; several for sequencing: 1-120, 860-1230</source>
        <translation>p. ex., 120-480; vários para sequenciamento: 1-120, 860-1230</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Positions in the template without gaps, from 1</source>
        <translation>Posições no molde sem lacunas, a partir de 1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Selection</source>
        <translation>Usar seleção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take the target from the selection in the alignment</source>
        <translation>Pegar o alvo da seleção no alinhamento</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Target:</source>
        <translation>Alvo:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>auto</source>
        <translation>auto</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>auto: the target length + 40</source>
        <translation>auto: comprimento do alvo + 40</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>auto: the target length + 400</source>
        <translation>auto: comprimento do alvo + 400</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>to</source>
        <translation>até</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Product size:</source>
        <translation>Tamanho do produto:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pairs to return:</source>
        <translation>Pares a retornar:</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases after a primer are not counted</source>
        <translation>Distância entre primers na mesma fita (PRIMER_SEQUENCING_SPACING); as primeiras 50 bases após um primer não contam</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Usable read length:</source>
        <translation>Comprimento útil da leitura:</translation>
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
        <translation>ót.</translation>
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
        <translation>Comprimento do primer (nt):</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Primer Tm:</source>
        <translation>Tm do primer:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Condições de Tm...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Select rows to see the primers as dashed arrows in the «Primer sites» row</source>
        <translation>Selecione linhas para ver os primers como setas tracejadas na linha de sítios de primers</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Add to Library</source>
        <translation>🎯 Adicionar à biblioteca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the selected primers (all, when no row is selected) to the primer library as «&lt;name&gt;_F1», «&lt;name&gt;_R1», …</source>
        <translation>Adicionar os primers selecionados (todos, quando nenhuma linha está selecionada) à biblioteca de primers como «&lt;nome&gt;_F1», «&lt;nome&gt;_R1», …</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Table</source>
        <translation>📋 Copiar tabela</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Select a region in the alignment first.</source>
        <translation>Selecione primeiro uma região no alinhamento.</translation>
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
        <translation>Referência (%1 bp)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>🔍 Check</source>
        <translation>🔍 Verificar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🛠 Design</source>
        <translation>🛠 Projetar</translation>
    </message>
    <message numerus="yes">
        <location line="+394"/>
        <source>%n of %1 primer(s) ticked: press «Check Ticked».</source>
        <translation>
            <numerusform>%n de %1 primer marcado: clique em «Verificar marcados».</numerusform>
            <numerusform>%n de %1 primers marcados: clique em «Verificar marcados».</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Sítios: na referência, + fita direta e − reversa, posições a partir de 1 (até 2 erros de pareamento, as últimas 8 bases exatas).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>Sítios: no consenso, + fita direta e − reversa, posições a partir de 1 (até 2 erros de pareamento, as últimas 8 bases exatas).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No template: binding sites are not searched.</source>
        <translation>Sem molde: os sítios de ligação não são procurados.</translation>
    </message>
    <message>
        <location line="-330"/>
        <source>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures are calculated by Primer3.</source>
        <translation>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — de «Condições de Tm»; a Tm e as estruturas secundárias são calculadas pelo Primer3.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Cannot read the target «%1»: use ranges like 120-480.</source>
        <translation>Não foi possível ler o alvo «%1»: use intervalos como 120-480.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The target %1-%2 is outside the template (1-%3).</source>
        <translation>O alvo %1-%2 está fora do molde (1-%3).</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>There is no template: align reads or load a reference first.</source>
        <translation>Não há molde: alinhe leituras ou carregue uma referência primeiro.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter a target (for example 120-480) or use the selection.</source>
        <translation>Informe um alvo (por exemplo, 120-480) ou use a seleção.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>PCR primers are designed around one target: enter a single range.</source>
        <translation>Primers de PCR são projetados ao redor de um único alvo: informe um só intervalo.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Design Primers</source>
        <translation>Projetar primers</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Primer3 was not found.</source>
        <translation>O Primer3 não foi encontrado.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in Alignment → External Tools, or choose its folder there.</source>
        <translation>O Primer3 (GPL-2.0-or-later) é um programa à parte que o ChromaZ executa, mas não inclui. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: baixe-o em Alinhamento → Programas externos ou escolha a pasta lá.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>External Tools...</source>
        <translation>Programas externos...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Running Primer3…</source>
        <translation>Executando o Primer3…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>The template has changed: run the design again.</source>
        <translation>O molde mudou: execute o projeto de novo.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Left primer (5&apos;→3&apos;)</source>
        <translation>Primer esquerdo (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Right primer (5&apos;→3&apos;)</source>
        <translation>Primer direito (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm L / R (°C)</source>
        <translation>Tm E / D (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC L / R (%)</source>
        <translation>GC E / D (%)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Product (bp)</source>
        <translation>Produto (bp)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dimers L / R / pair (°C)</source>
        <translation>Dímeros E / D / par (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Hairpins L / R (°C)</source>
        <translation>Grampos E / D (°C)</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+30"/>
        <source>Penalty</source>
        <translation>Penalidade</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C
Self-dimers L any %5 / 3&apos; %6, R any %7 / 3&apos; %8; pair any %9 / 3&apos; %10 °C
3&apos; end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14</source>
        <translation>Esquerdo %1 (+), direito %2 (−); produto %3 bp, Tm do produto %4 °C
Autodímeros E qualquer %5 / 3&apos; %6, D qualquer %7 / 3&apos; %8; par qualquer %9 / 3&apos; %10 °C
ΔG da extremidade 3&apos; E %11, D %12 kcal/mol; penalidades E %13, D %14</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Primer3 found no primer pairs.</source>
        <translation>O Primer3 não encontrou pares de primers.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n primer pair(s) (best first).</source>
        <translation>
            <numerusform>%n par de primers (o melhor primeiro).</numerusform>
            <numerusform>%n pares de primers (os melhores primeiro).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Primer (5&apos;→3&apos;)</source>
        <translation>Primer (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>Fita</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position</source>
        <translation>Posição</translation>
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
        <translation>Dímeros qualquer / 3&apos; (°C)</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>Hairpin (°C)</source>
        <translation>Grampo (°C)</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Reads %1 from %2; 3&apos; end ΔG %3 kcal/mol</source>
        <translation>Lê %1 a partir de %2; ΔG da extremidade 3&apos; %3 kcal/mol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>leftwards (reverse strand)</source>
        <translation>para a esquerda (fita reversa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>rightwards (forward strand)</source>
        <translation>para a direita (fita direta)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Primer3 found no sequencing primers.</source>
        <translation>O Primer3 não encontrou primers de sequenciamento.</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n sequencing primer(s) (forward reads rightwards, reverse leftwards).</source>
        <translation>
            <numerusform>%n primer de sequenciamento (os diretos leem para a direita, os reversos para a esquerda).</numerusform>
            <numerusform>%n primers de sequenciamento (os diretos leem para a direita, os reversos para a esquerda).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer</source>
        <translation>Primer</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Sequência (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (strand, position)</source>
        <translation>Sítios (fita, posição)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>3&apos; end ΔG (kcal/mol)</source>
        <translation>ΔG da extremidade 3&apos; (kcal/mol)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Notes</source>
        <translation>Notas</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>not checked (Primer3 stopped earlier)</source>
        <translation>não verificado (o Primer3 parou antes)</translation>
    </message>
    <message numerus="yes">
        <location line="-236"/>
        <source>Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3&apos; end stability); %n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.</source>
        <translation>
            <numerusform>Marque os primers da biblioteca a verificar com o Primer3 (Tm, GC, autodímeros, grampo, estabilidade da extremidade 3&apos;); %n marcado. Os sítios de ligação no molde aparecem na hora; selecione linhas para vê-los no alinhamento.</numerusform>
            <numerusform>Marque os primers da biblioteca a verificar com o Primer3 (Tm, GC, autodímeros, grampo, estabilidade da extremidade 3&apos;); %n marcados. Os sítios de ligação no molde aparecem na hora; selecione linhas para vê-los no alinhamento.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check Ticked</source>
        <translation>🔍 Verificar marcados</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter the target and press «Design» for PCR primer pairs.</source>
        <translation>Informe o alvo e clique em «Projetar» para pares de primers de PCR.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter the target(s) and press «Design» for sequencing primers.</source>
        <translation>Informe o(s) alvo(s) e clique em «Projetar» para primers de sequenciamento.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Tick the primers to check in the first column.</source>
        <translation>Marque na primeira coluna os primers a verificar.</translation>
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
        <translation>sem resultado</translation>
    </message>
    <message numerus="yes">
        <location line="+126"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (fita %2), %n erro de pareamento</numerusform>
            <numerusform>%1 (fita %2), %n erros de pareamento</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>reversa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>direta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No binding site on the template (up to 2 mismatches, the last 8 bases exact)</source>
        <translation>Nenhum sítio de ligação no molde (até 2 erros de pareamento, as últimas 8 bases exatas)</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%n primer(s) checked</source>
        <translation>
            <numerusform>%n primer verificado</numerusform>
            <numerusform>%n primers verificados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n not checked (see Notes)</source>
        <translation>
            <numerusform>, %n não verificado (veja Notas)</numerusform>
            <numerusform>, %n não verificados (veja Notas)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Warning: %1</source>
        <translation>Aviso: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tick to check this primer with Primer3</source>
        <translation>Marque para verificar este primer com o Primer3</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>reference</source>
        <translation>referência</translation>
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
        <translation>Par de PCR %1, produto %2 bp</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>sequencing primer</source>
        <translation>primer de sequenciamento</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n primer(s) added to the library (%1).</source>
        <translation>
            <numerusform>%n primer adicionado à biblioteca (%1).</numerusform>
            <numerusform>%n primers adicionados à biblioteca (%1).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These primers are already in the library.</source>
        <translation>Estes primers já estão na biblioteca.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n row(s) copied as tab-separated text.</source>
        <translation>
            <numerusform>%n linha copiada como texto separado por tabulações.</numerusform>
            <numerusform>%n linhas copiadas como texto separado por tabulações.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrimersTab</name>
    <message>
        <location filename="../primerstab.cpp" line="+55"/>
        <source>Add...</source>
        <translation>Adicionar...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add a primer by name and sequence</source>
        <translation>Adicionar um primer por nome e sequência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste</source>
        <translation>Colar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from the clipboard: lines «name&lt;TAB&gt;sequence» or FASTA</source>
        <translation>Adicionar primers da área de transferência: linhas «nome&lt;TAB&gt;sequência» ou FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Import FASTA...</source>
        <translation>Importar FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from a FASTA file</source>
        <translation>Adicionar primers de um arquivo FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export FASTA...</source>
        <translation>Exportar FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the selected primers (or all) as FASTA</source>
        <translation>Salvar os primers selecionados (ou todos) como FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Remover</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Remove the selected own primers (built-in primers can only be hidden)</source>
        <translation>Remover os primers próprios selecionados (os integrados só podem ser ocultados)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name</source>
        <translation>Nome</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>Sequência (5&apos;→3&apos;)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>Comprimento</translation>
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
        <translation>Sítios (ref.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Cons)</source>
        <translation>Sítios (cons.)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the binding sites in the «Primer sites» row and use the primer for vector trimming (the Primer3 check uses the selected rows instead)</source>
        <translation>Mostrar os sítios de ligação na linha «PRIMERS» e usar o primer para aparar o vetor (a verificação com o Primer3 usa as linhas selecionadas)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Binding sites: + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact); double-click a row to show its first site</source>
        <translation>Sítios de ligação: + fita direta e − reversa, posições a partir de 1 (até 2 erros de pareamento, as últimas 8 bases exatas); clique duplo numa linha mostra o primeiro sítio</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)</source>
        <translation>Tm por vizinhos mais próximos com as «Condições de Tm» (menu 🎯 Primers)</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Built-in primer (Addgene sequencing primers list): can be hidden, not removed</source>
        <translation>Primer integrado (lista de primers de sequenciamento da Addgene): pode ser ocultado, não removido</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Added for this session (--primers): not saved</source>
        <translation>Adicionado para esta sessão (--primers): não é salvo</translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1 (fita %2), %n erro de pareamento</numerusform>
            <numerusform>%1 (fita %2), %n erros de pareamento</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>reversa</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>direta</translation>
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
        <translation>esta sessão: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n primer(s), %1 shown</source>
        <translation>
            <numerusform>%n primer, %1 exibidos</numerusform>
            <numerusform>%n primers, %1 exibidos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+43"/>
        <location line="+14"/>
        <location line="+10"/>
        <source>Add Primer</source>
        <translation>Adicionar primer</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>5&apos;→3&apos;, IUPAC codes allowed</source>
        <translation>5&apos;→3&apos;, códigos IUPAC permitidos</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Nome:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence:</source>
        <translation>Sequência:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Nota:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N).</source>
        <translation>Informe um nome e uma sequência de códigos de nucleotídeos IUPAC (A C G T R Y S W K M B D H V N).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This primer is already in the library.</source>
        <translation>Este primer já está na biblioteca.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste Primers</source>
        <translation>Colar primers</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The clipboard has no primers: expected lines «name&lt;TAB&gt;sequence» or FASTA.</source>
        <translation>A área de transferência não tem primers: esperam-se linhas «nome&lt;TAB&gt;sequência» ou FASTA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> · %1 pasted</source>
        <translation> · %1 colados</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+2"/>
        <source>Import Primers</source>
        <translation>Importar primers</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)</source>
        <translation>FASTA (*.fasta *.fa *.fas *.txt);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be read:
</source>
        <translation>Não foi possível ler o arquivo:
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No primers were found in the file.</source>
        <translation>Nenhum primer encontrado no arquivo.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 of %2 primers added (the others are already in the library).</source>
        <translation>%1 de %2 primers adicionados (os outros já estão na biblioteca).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+4"/>
        <source>Export Primers</source>
        <translation>Exportar primers</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
</source>
        <translation>Não foi possível gravar o arquivo:
</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Remove Primers</source>
        <translation>Remover primers</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Built-in primers cannot be removed; untick «Show» to hide them.</source>
        <translation>Primers integrados não podem ser removidos; desmarque «Mostrar» para ocultá-los.</translation>
    </message>
</context>
<context>
    <name>SnapGene</name>
    <message>
        <location filename="../snapgene.cpp" line="+128"/>
        <source>The file could not be opened.</source>
        <translation>Não foi possível abrir o arquivo.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file is larger than 50 MB.</source>
        <translation>O arquivo tem mais de 50 MB.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The file is damaged (a truncated packet header).</source>
        <translation>O arquivo está corrompido (cabeçalho de pacote truncado).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file is damaged (a packet is longer than the rest of the file).</source>
        <translation>O arquivo está corrompido (um pacote é maior que o resto do arquivo).</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+23"/>
        <source>This is not a SnapGene .dna file.</source>
        <translation>Este não é um arquivo .dna do SnapGene.</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>The DNA packet is empty.</source>
        <translation>O pacote de DNA está vazio.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>The file has no DNA sequence.</source>
        <translation>O arquivo não tem sequência de DNA.</translation>
    </message>
</context>
<context>
    <name>ToolIO</name>
    <message>
        <location filename="../samalign.cpp" line="+175"/>
        <source>Could not write %1: %2</source>
        <translation>Não foi possível gravar %1: %2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 could not be started (%2): %3</source>
        <translation>Não foi possível iniciar %1 (%2): %3</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 stopped unexpectedly%2</source>
        <translation>%1 parou inesperadamente%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 failed (exit code %2)%3</source>
        <translation>%1 falhou (código de saída %2)%3</translation>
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
        <translation>Neighbor-Joining: árvore não enraizada, enraizada na referência ou no ponto médio do caminho mais longo; UPGMA: árvore enraizada que supõe taxa constante</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Jukes–Cantor</source>
        <translation>Jukes–Cantor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>p-distance</source>
        <translation>distância p</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Distance: share of differing bases (p-distance) or its Jukes–Cantor correction for multiple substitutions. Only columns where both sequences have A, C, G or T are compared</source>
        <translation>Distância: proporção de bases diferentes (distância p) ou sua correção de Jukes–Cantor para substituições múltiplas. Só são comparadas as colunas em que ambas as sequências têm A, C, G ou T</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Min overlap:</source>
        <translation> Sobreposição mín.:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> bp</source>
        <translation> pb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree</source>
        <translation>Mínimo de colunas comparadas para um par de sequências; sequências com menos sobreposição ficam fora da árvore</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reference</source>
        <translation>Referência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reference to the tree and root the Neighbor-Joining tree at it</source>
        <translation>Adicionar a referência à árvore e enraizar nela a árvore Neighbor-Joining</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reads below the line</source>
        <translation>Leituras abaixo da linha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reads below the red line (not in the contig), in red</source>
        <translation>Adicionar em vermelho as leituras abaixo da linha vermelha (fora do contig)</translation>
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
        <translation>Salvar Newick...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Image (PNG, PDF)...</source>
        <translation>Salvar imagem (PNG, PDF)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Distance Matrix</source>
        <translation>Copiar matriz de distâncias</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Too many sequences for a tree: %1 (at most %2)</source>
        <translation>Sequências demais para uma árvore: %1 (no máximo %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>A tree needs at least 2 sequences that overlap by %n column(s) or more</source>
        <translation>
            <numerusform>Uma árvore precisa de pelo menos 2 sequências com sobreposição de %n coluna ou mais</numerusform>
            <numerusform>Uma árvore precisa de pelo menos 2 sequências com sobreposição de %n colunas ou mais</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n sequence(s)</source>
        <translation>
            <numerusform>%n sequência</numerusform>
            <numerusform>%n sequências</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rooted at the reference</source>
        <translation>enraizada na referência</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>midpoint root</source>
        <translation>raiz no ponto médio</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>scale: substitutions per site</source>
        <translation>escala: substituições por sítio</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>scale: differences per site</source>
        <translation>escala: diferenças por sítio</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>not in the tree (overlap &lt; %1 bp): %2</source>
        <translation>fora da árvore (sobreposição &lt; %1 pb): %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Save Tree (Newick)</source>
        <translation>Salvar árvore (Newick)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Newick (*.nwk *.newick *.tree);;All Files (*)</source>
        <translation>Newick (*.nwk *.newick *.tree);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+49"/>
        <source>Save Tree</source>
        <translation>Salvar árvore</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+49"/>
        <source>Could not write %1</source>
        <translation>Não foi possível gravar %1</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Save Tree Image</source>
        <translation>Salvar imagem da árvore</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png);;PDF (*.pdf)</source>
        <translation>Imagem PNG (*.png);;PDF (*.pdf)</translation>
    </message>
</context>
<context>
    <name>TreeView</name>
    <message>
        <location line="-203"/>
        <source>Click to show the sequence in the alignment</source>
        <translation>Clique para mostrar a sequência no alinhamento</translation>
    </message>
</context>
<context>
    <name>TrimSettingsDialog</name>
    <message>
        <location filename="../trimsettingsdialog.cpp" line="+12"/>
        <source>Trim Settings</source>
        <translation>Configurações de aparagem</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings.</source>
        <translation>«✂ Aparar por qualidade» apara de uma vez as extremidades de baixa qualidade de todas as leituras com estas configurações.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott (error limit)</source>
        <translation>Mott (limite de erro)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred threshold</source>
        <translation>Limiar Phred</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);
Phred threshold cuts bases below the threshold from both ends</source>
        <translation>O Mott mantém o trecho da leitura com o melhor equilíbrio de qualidade (algoritmo de Mott modificado);
o limiar Phred corta nas duas extremidades as bases abaixo do limiar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Method:</source>
        <translation>Método:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)</source>
        <translation>Bases com probabilidade de erro acima deste limite contam contra o trecho mantido (0.05 ≈ Phred 13)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error limit:</source>
        <translation>Limite de erro:</translation>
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
        <translation>sem limite</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads that would become shorter are not trimmed; they are listed in the status bar</source>
        <translation>Leituras que ficariam menores não são aparadas; elas são listadas na barra de status</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep reads whole if shorter than:</source>
        <translation>Manter leituras inteiras se menores que:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim reads when loading</source>
        <translation>Aparar leituras ao carregar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New reads are trimmed with these settings before they are aligned (one Undo step with the loading)</source>
        <translation>Leituras novas são aparadas com estas configurações antes de serem alinhadas (um só passo de desfazer junto com o carregamento)</translation>
    </message>
</context>
<context>
    <name>VirtualGelDialog</name>
    <message>
        <location filename="../virtualgel.cpp" line="+39"/>
        <source>Virtual Gel — restriction digest</source>
        <translation>Gel virtual — digestão de restrição</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Select enzymes (up to %3):</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Escolha enzimas (até %3):</translation>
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
        <translation>Molécula circular (plasmídeo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add undigested lane</source>
        <translation>Adicionar canaleta não digerida</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Save gel as PNG…</source>
        <translation>Salvar o gel como PNG…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save gel image</source>
        <translation>Salvar imagem do gel</translation>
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
        <translation>Não foi possível salvar:
%1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Uncut</source>
        <translation>Não digerido</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncut: %1 bp
</source>
        <translation>Não digerido: %1 bp
</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%1 (%n cut(s) at %2): %3 bp
</source>
        <translation>
            <numerusform>%1 (%n corte em %2): %3 bp
</numerusform>
            <numerusform>%1 (%n cortes em %2): %3 bp
</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Only the first %1 selected enzymes are shown.</source>
        <translation>Só as primeiras %1 enzimas selecionadas são exibidas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select one or more enzymes in the list.</source>
        <translation>Selecione uma ou mais enzimas na lista.</translation>
    </message>
</context>
</TS>
