<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
<context>
    <name>Ab1Parser</name>
    <message>
        <location filename="../ab1parser.cpp" line="+101"/>
        <source>Failed to open SCF file</source>
        <translation>无法打开 SCF 文件</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Invalid SCF format</source>
        <translation>SCF 格式无效</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Unsupported SCF sample size</source>
        <translation>不支持的 SCF 样本大小</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Corrupt SCF header</source>
        <translation>SCF 文件头已损坏</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Truncated SCF samples</source>
        <translation>SCF 采样数据不完整</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Truncated SCF bases</source>
        <translation>SCF 碱基数据不完整</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>SCF contains no bases</source>
        <translation>SCF 文件中没有碱基</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to open file</source>
        <translation>无法打开文件</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Corrupt ABIF directory</source>
        <translation>ABIF 目录已损坏</translation>
    </message>
    <message>
        <location line="+109"/>
        <source>No sequence found in AB1 file</source>
        <translation>AB1 文件中未找到序列</translation>
    </message>
</context>
<context>
    <name>AlignJob</name>
    <message>
        <location filename="../alignjob.cpp" line="+35"/>
        <source>Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), a shorter reference, or fewer threads.</source>
        <translation>内存不足，无法完成比对。请使用 Wavefront (WFA)、Bowtie 2 或 minimap2 算法（需要已加载的参考序列）、更短的参考序列或更少的线程。</translation>
    </message>
    <message>
        <location line="+51"/>
        <location line="+568"/>
        <source>Alignment failed: %1</source>
        <translation>比对失败：%1</translation>
    </message>
    <message>
        <location line="-533"/>
        <source>The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.</source>
        <translation>算法 %1 比对一条读段大约需要 %2 内存（参考序列 %3 bp，最长读段 %4 bp），超过了 %5 的上限。请使用 Wavefront (WFA)、Bowtie 2 或 minimap2 算法（需要已加载的参考序列）或更短的参考序列。</translation>
    </message>
    <message>
        <location line="+221"/>
        <source>%1 aligns reads to a reference sequence: load one first (Load Reference).</source>
        <translation>%1 将读段比对到参考序列：请先加载参考序列（“加载参考序列”）。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.</source>
        <translation>未找到 %1。请安装它（比对 → 外部程序…）或选择其他算法。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.</source>
        <translation>minimap2 %1 版本过旧：需要 2.%2 或更高版本，请更新 minimap2。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unknown version)</source>
        <translation>（版本未知）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The %1 preset needs minimap2 2.%2 or later (installed: %3).</source>
        <translation>预设 %1 需要 minimap2 2.%2 或更高版本（已安装：%3）。</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>%1 failed.</source>
        <translation>%1 运行失败。</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>%1: %2 aligned, %3 not aligned</source>
        <translation>%1：已比对 %2 条，未比对 %3 条</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n long read(s) clipped at the reference ends</source>
        <translation>
            <numerusform>；%n 条长读段在参考序列两端被截短</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Alignment failed.</source>
        <translation>比对失败。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Choosing seed orientation</source>
        <translation>正在确定种子读段的方向</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>threads limited to %1 to fit the memory budget</source>
        <translation>线程数限制为 %1，以免超出内存</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Progressive multiple alignment</source>
        <translation>渐进式多序列比对</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The progressive multiple alignment failed.</source>
        <translation>渐进式多序列比对失败。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Aligning reads</source>
        <translation>正在比对读段</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Refining consensus (round %1)</source>
        <translation>正在优化一致序列（第 %1 轮）</translation>
    </message>
    <message numerus="yes">
        <location line="+46"/>
        <source>Contig %1, %n read(s) left: %2</source>
        <translation>
            <numerusform>重叠群 %1，剩余 %n 条读段：%2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BookmarksTab</name>
    <message>
        <location filename="../bookmarkstab.cpp" line="+23"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete the selected bookmarks (Delete)</source>
        <translation>删除所选书签（Delete）</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Position</source>
        <translation>位置</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>长度</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>备注</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>With a user reference a bookmark follows its reference positions after re-alignment; with the automatic contig it stays in its column and may move. Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.</source>
        <translation>使用自定义参考序列时，重新比对后书签会跟随其参考序列位置；使用自动重叠群时，书签留在原来的列中，可能会移动。Ctrl+B — 设置或删除，F2 — 备注，Ctrl+Alt+→ / ← — 下一个和上一个。</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No bookmarks (Ctrl+B sets one on the selection)</source>
        <translation>没有书签（按 Ctrl+B 在所选区域设置书签）</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n bookmark(s)</source>
        <translation>
            <numerusform>%n 个书签</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>Bowtie2</name>
    <message>
        <location filename="../bowtie2.cpp" line="+86"/>
        <source>Bowtie 2 was not found (bowtie2-align-s and bowtie2-build-s).</source>
        <translation>未找到 Bowtie 2（bowtie2-align-s 和 bowtie2-build-s）。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not create a temporary folder for Bowtie 2: %1</source>
        <translation>无法为 Bowtie 2 创建临时文件夹：%1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2: building index</source>
        <translation>Bowtie 2：正在构建索引</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bowtie 2: aligning reads</source>
        <translation>Bowtie 2：正在比对读段</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bowtie 2 did not write its result (%1).</source>
        <translation>Bowtie 2 没有写出结果（%1）。</translation>
    </message>
</context>
<context>
    <name>ContigWidget</name>
    <message>
        <location filename="../contigwidget.cpp" line="+101"/>
        <source>sequence is too short</source>
        <translation>序列太短</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>only unambiguous A/C/G/T bases are supported</source>
        <translation>只支持确定的碱基 A/C/G/T</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>primer concentration is not set</source>
        <translation>未设置引物浓度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>salt concentration is not set</source>
        <translation>未设置盐浓度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unsupported dinucleotide</source>
        <translation>不支持的二核苷酸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>thermodynamic model is not applicable</source>
        <translation>热力学模型不适用</translation>
    </message>
    <message>
        <location line="+413"/>
        <source>Restriction Enzymes</source>
        <translation>限制性内切酶</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No restriction enzymes loaded in database.</source>
        <translation>数据库中没有加载限制性内切酶。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select Restriction Enzymes to Display</source>
        <translation>选择要显示的限制性内切酶</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Filter:</source>
        <translation>🔍 筛选：</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)...</source>
        <translation>输入酶名称或别名（例如 EcoRI、PsiI、BamHI）...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> Count sites in:</source>
        <translation> 统计位点于：</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+3062"/>
        <location line="+1388"/>
        <source>Consensus</source>
        <translation>一致序列</translation>
    </message>
    <message>
        <location line="-4449"/>
        <location line="+4449"/>
        <location line="+552"/>
        <source>Reference</source>
        <translation>参考序列</translation>
    </message>
    <message>
        <location line="-4996"/>
        <source>Enzyme</source>
        <translation>酶</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Site</source>
        <translation>识别位点</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites</source>
        <translation>位点数</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Selected: &lt;b&gt;%1&lt;/b&gt; / %2 enzymes</source>
        <translation>已选：&lt;b&gt;%1&lt;/b&gt; / %2 种酶</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Check All</source>
        <translation>全选</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncheck All</source>
        <translation>全不选</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Invert</source>
        <translation>反选</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Unique cutters</source>
        <translation>单切点酶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Two cutters</source>
        <translation>双切点酶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Non-cutters</source>
        <translation>不切割的酶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Site ≥ 6 bp</source>
        <translation>位点 ≥ 6 bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)</source>
        <translation>只保留识别位点至少有 6 个确定碱基的已选酶（在“单切点酶”之后：单切点的 6 碱基以上酶）</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set:</source>
        <translation>酶组：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>— choose a saved set —</source>
        <translation>— 选择已保存的酶组 —</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save as...</source>
        <translation>另存为...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save Enzyme Set</source>
        <translation>保存酶组</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name of the set:</source>
        <translation>酶组名称：</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1052"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location line="-422"/>
        <source>selected ORF</source>
        <translation>所选 ORF</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Sequence &amp; Protein Properties</source>
        <translation>序列与蛋白质性质</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Length:&lt;/b&gt; %1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC Content:&lt;/b&gt; %2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT Content:&lt;/b&gt; %3%</source>
        <translation>&lt;b&gt;长度：&lt;/b&gt;%1 bp &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;GC 含量：&lt;/b&gt;%2% &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;AT 含量：&lt;/b&gt;%3%</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tm, Wallace rule:&lt;/b&gt; %1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C); intended for &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm, GC formula:&lt;/b&gt; %2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)&lt;/span&gt;</source>
        <translation>&lt;b&gt;Tm（Wallace 规则）：&lt;/b&gt;%1 °C &lt;span style=&apos;color:gray&apos;&gt;(2·(A+T) + 4·(G+C)；适用于 &amp;lt; 14 nt)&lt;/span&gt;&lt;br&gt;&lt;b&gt;Tm（GC 公式）：&lt;/b&gt;%2 °C &lt;span style=&apos;color:gray&apos;&gt;(64.9 + 41·(G+C − 16.4)/N；适用于 ≥ 14 nt)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amount</source>
        <translation>用量</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH（合成寡核苷酸）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-磷酸</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-三磷酸（转录的 RNA）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧮 Open in Calculators</source>
        <translation>🧮 在计算器中打开</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)</source>
        <translation>用这条序列打开实验计算器（稀释、连接、组装、吸光度…）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>5&apos; end:</source>
        <translation>5&apos; 端：</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Not available: the selection has characters other than IUPAC nucleotide codes.</source>
        <translation>不可用：所选区域含有不是 IUPAC 核苷酸代码的字符。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Molecular weight:&lt;/b&gt; single strand %1 g/mol, double strand %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt; (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg</source>
        <translation>&lt;b&gt;分子量：&lt;/b&gt;单链 %1 g/mol，双链 %2 g/mol&lt;br&gt;&lt;b&gt;ε260&lt;/b&gt;（单链，按碱基组成）：%3 L/(mol·cm)；1 OD260 = %4 nmol = %5 µg</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)</source>
        <translation>&lt;br&gt;&lt;b&gt;1 ng&lt;/b&gt; = %1 pmol = %2 个拷贝（单链）；%3 pmol = %4 个拷贝（双链）</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Nucleotide Sequence (with 1-based coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;核苷酸序列（坐标从 1 开始）：&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations</source>
        <translation>最近邻法 Tm（SantaLucia 1998）：请输入盐浓度和引物浓度</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Na⁺ / K⁺ concentration:</source>
        <translation>Na⁺ / K⁺ 浓度：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mg²⁺ concentration (optional):</source>
        <translation>Mg²⁺ 浓度（可选）：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer concentration:</source>
        <translation>引物浓度：</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate.</source>
        <translation>输入 Na⁺（或 Mg²⁺）浓度和引物浓度即可计算。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not available: %1</source>
        <translation>不可用：%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;br&gt;&lt;i&gt;Self-complementary sequence (symmetry correction applied).&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;自互补序列（已应用对称校正）。&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;br&gt;&lt;i&gt;The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;最近邻模型适用于约 60 nt 以内的寡核苷酸。&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Tm (nearest-neighbor): %1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol&lt;br&gt;Monovalent-equivalent cation concentration: %5 mM%6</source>
        <translation>&lt;b&gt;Tm（最近邻法）：%1 °C&lt;/b&gt;&lt;br&gt;ΔH = %2 kcal/mol，ΔS = %3 cal/(K·mol)（已做盐校正），ΔG(37 °C) = %4 kcal/mol&lt;br&gt;一价阳离子等效浓度：%5 mM%6</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>&lt;b&gt;GC Content Profile&lt;/b&gt; (Sliding window: %1 bp, baseline: 50%):</source>
        <translation>&lt;b&gt;GC 含量曲线&lt;/b&gt;（滑动窗口：%1 bp，基线：50%）：</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🧬 Nucleotide Properties</source>
        <translation>🧬 核苷酸性质</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;Translated Length:&lt;/b&gt; %1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;Molecular Weight:&lt;/b&gt; %2 Da (~%3 kDa)</source>
        <translation>&lt;b&gt;翻译长度：&lt;/b&gt;%1 aa &amp;nbsp;&amp;nbsp;|&amp;nbsp;&amp;nbsp; &lt;b&gt;分子量：&lt;/b&gt;%2 Da（约 %3 kDa）</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;pI:&lt;/b&gt; %1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Charge at pH 7:&lt;/b&gt; %2 &lt;span style=&apos;color:gray&apos;&gt;(Bjellqvist pK values, as ExPASy Compute pI/Mw)&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280:&lt;/b&gt; %3 L/(mol·cm) with all Cys in cystines, %4 with all Cys reduced &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l):&lt;/b&gt; %5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)&lt;/span&gt;</source>
        <translation>&lt;b&gt;pI：&lt;/b&gt;%1 &amp;nbsp;|&amp;nbsp; &lt;b&gt;pH 7 时的电荷：&lt;/b&gt;%2 &lt;span style=&apos;color:gray&apos;&gt;（Bjellqvist pK 值，与 ExPASy Compute pI/Mw 相同）&lt;/span&gt;&lt;br&gt;&lt;b&gt;ε280：&lt;/b&gt;所有 Cys 形成胱氨酸时 %3 L/(mol·cm)，所有 Cys 还原时 %4 &amp;nbsp;|&amp;nbsp; &lt;b&gt;Abs 0.1 % (1 g/l)：&lt;/b&gt;%5 / %6 &lt;span style=&apos;color:gray&apos;&gt;(Trp 5500，Tyr 1490，胱氨酸 125；Pace et al. 1995)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;br&gt;&lt;b&gt;Composition:&lt;/b&gt; </source>
        <translation>&lt;br&gt;&lt;b&gt;组成：&lt;/b&gt; </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Protein Sequence (%1, N- to C-terminus, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;蛋白质序列（%1，从 N 端到 C 端，带坐标）：&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Translated Protein Sequence (Frame +1, with coordinates):&lt;/b&gt;</source>
        <translation>&lt;b&gt;翻译的蛋白质序列（读码框 +1，带坐标）：&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Kyte-Doolittle Hydrophobicity Profile&lt;/b&gt; (Window: %1 aa, neutral: 0.0):</source>
        <translation>&lt;b&gt;Kyte-Doolittle 疏水性曲线&lt;/b&gt;（窗口：%1 aa，中性：0.0）：</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▲ Hydrophobic</source>
        <translation>▲ 疏水</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>▼ Hydrophilic</source>
        <translation>▼ 亲水</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧪 Protein Properties (%1)</source>
        <translation>🧪 蛋白质性质（%1）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🧪 Protein Properties (Frame +1)</source>
        <translation>🧪 蛋白质性质（读码框 +1）</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped</source>
        <translation>GenBank：已转移 %1 个参考序列注释，跳过了 %2 个只被一致序列部分覆盖的注释</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>GenBank: %1 reference features transferred</source>
        <translation>GenBank：已转移 %1 个参考序列注释</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export GenBank File</source>
        <translation>导出 GenBank 文件</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GenBank Files (*.gb *.gbk);;All Files (*)</source>
        <translation>GenBank 文件 (*.gb *.gbk);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export GenBank</source>
        <translation>导出 GenBank</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>未导出任何内容：没有一致序列，或无法写入文件：
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print &amp; Export Alignment Report</source>
        <translation>打印和导出比对报告</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Output Target</source>
        <translation>输出目标</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as PDF Document (*.pdf)</source>
        <translation>保存为 PDF 文档 (*.pdf)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send to System / Physical Printer</source>
        <translation>发送到系统打印机 / 物理打印机</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+3799"/>
        <source>Browse...</source>
        <translation>浏览...</translation>
    </message>
    <message>
        <location line="-3791"/>
        <location line="+82"/>
        <location line="+5"/>
        <source>Export PDF Report</source>
        <translation>导出 PDF 报告</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>PDF Files (*.pdf)</source>
        <translation>PDF 文件 (*.pdf)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Included Content</source>
        <translation>包含的内容</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Print chromatogram peak curves (Traces)</source>
        <translation>打印色谱图峰形曲线</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print Phred quality bars</source>
        <translation>打印 Phred 质量条</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Print translated amino acid frames (ORF A &amp;&amp; B)</source>
        <translation>打印翻译的氨基酸读码框（ORF A 和 B）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Reference sequence</source>
        <translation>包含参考序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include Consensus sequence</source>
        <translation>包含一致序列</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bases per line / block:</source>
        <translation>每行 / 每块的碱基数：</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Full Report (Traces + ORFs)</source>
        <translation>完整报告（色谱图和 ORF）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequences Only (Compact)</source>
        <translation>仅序列（紧凑）</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Print / Export</source>
        <translation>打印 / 导出</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a file name for the PDF report.</source>
        <translation>请输入 PDF 报告的文件名。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The PDF report could not be written to:
</source>
        <translation>无法将 PDF 报告写入：
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
Check that the folder exists and is writable, and that the file is not open in another program.</source>
        <translation>
请检查文件夹是否存在且可写，以及该文件是否已在其他程序中打开。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Export Completed</source>
        <translation>导出完成</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>PDF report successfully generated:
</source>
        <translation>已生成 PDF 报告：
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Print</source>
        <translation>打印</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The report could not be sent to the printer.</source>
        <translation>无法将报告发送到打印机。</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Block %1 (Bases %2 - %3)</source>
        <translation>第 %1 块（碱基 %2 - %3）</translation>
    </message>
    <message>
        <location line="+312"/>
        <source>Mott, error limit %1</source>
        <translation>Mott，错误上限 %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred &lt; %1</source>
        <translation>Phred &lt; %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quality trimming (%1): %2 of %3 reads trimmed</source>
        <translation>按质量修剪（%1）：已修剪 %2 / %3 条读段</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>; kept whole (would be shorter than %1 bases): %2</source>
        <translation>；保持完整（修剪后会短于 %1 个碱基）：%2</translation>
    </message>
    <message>
        <location line="+180"/>
        <source>The file could not be opened for writing: %1</source>
        <translation>无法打开文件进行写入：%1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The project is too large to save: %1 MB of data, the limit is %2 MB. Remove some reads (for example, those not included in the contig) and try again.</source>
        <translation>项目太大，无法保存：数据 %1 MB，上限为 %2 MB。请删除一些读段（例如未纳入重叠群的读段）后重试。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The project data could not be compressed within the size limit.</source>
        <translation>无法在大小上限内压缩项目数据。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Writing failed: %1</source>
        <translation>写入失败：%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be saved: %1</source>
        <translation>无法保存文件：%1</translation>
    </message>
    <message>
        <location line="+460"/>
        <source> · PH: %1</source>
        <translation> · PH: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: low Q (%1)</source>
        <translation> · PH：Q 值低（%1）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: outside region</source>
        <translation> · PH：在区域之外</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: no trace</source>
        <translation> · PH：无色谱图</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · PH: not aligned</source>
        <translation> · PH：未比对</translation>
    </message>
    <message>
        <location line="+698"/>
        <location line="+4"/>
        <location line="+17"/>
        <source>Virtual Gel</source>
        <translation>虚拟凝胶</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>There is no consensus sequence yet. Open and align reads first.</source>
        <translation>还没有一致序列。请先打开并比对读段。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No restriction enzymes loaded in the database.</source>
        <translation>数据库中没有加载限制性内切酶。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>None of the loaded enzymes cuts the consensus sequence.</source>
        <translation>已加载的酶都不切割一致序列。</translation>
    </message>
    <message>
        <location line="+352"/>
        <source>%1 %2 aa%3</source>
        <translation>%1 %2 aa%3</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>, partial</source>
        <translation>，不完整</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⛔ Sequences below not included in contig (Identity &lt; %1%)</source>
        <translation>⛔ 以下序列未纳入重叠群（一致度 &lt; %1%）</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>CONTIG (Auto):</source>
        <translation>重叠群（自动）：</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>REF (FASTA):</source>
        <translation>参考序列（FASTA）：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>CONSENSUS:</source>
        <translation>一致序列：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>FEATURES:</source>
        <translation>注释：</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PRIMERS:</source>
        <translation>引物：</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>ORFs (ref):</source>
        <translation>ORF（参考）：</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ORFs (cons):</source>
        <translation>ORF（一致）：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ORF %1 %2%3:</source>
        <translation>ORF %1 %2%3:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>not aligned</source>
        <translation>未比对</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Not aligned to the reference (placed without gaps at its start)</source>
        <translation>未比对到参考序列（无空位地放在其起始处）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Identity %1%%2</source>
        <translation>一致度 %1%%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, reverse complement</source>
        <translation>，反向互补</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not included in the contig</source>
        <translation>未纳入重叠群</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 bases beyond the reference end were clipped</source>
        <translation>已截掉参考序列末端之外的 %1 个碱基</translation>
    </message>
    <message>
        <location line="+289"/>
        <source>Copy Selection as Image</source>
        <translation>将所选区域复制为图像</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is too large to copy as an image at this zoom level.
Zoom out or select fewer columns and try again.</source>
        <translation>在当前缩放下，所选区域太大，无法复制为图像。
请缩小视图或选择更少的列后重试。</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Select Feature</source>
        <translation>选择注释</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Feature Sequence</source>
        <translation>📋 复制注释序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧪 Translate Feature</source>
        <translation>🧪 翻译注释</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>▭ Select Whole Sequence (Ctrl+A)</source>
        <translation>▭ 选择整条序列 (Ctrl+A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Copy Sequence (Ctrl+C)</source>
        <translation>📋 复制序列（Ctrl+C）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 将所选区域复制为图像</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 将所选区域导出为 PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 将所选区域导出为 PNG（300 dpi）...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🔍 Send to NCBI BLASTp</source>
        <translation>🔍 发送到 NCBI BLASTp</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔍 Send to NCBI BLASTn</source>
        <translation>🔍 发送到 NCBI BLASTn</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📊 Sequence &amp;&amp; Protein Properties</source>
        <translation>📊 序列与蛋白质性质</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 设计引物...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔊 Read Sequence Aloud</source>
        <translation>🔊 朗读序列</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🔇 Stop Reading</source>
        <translation>🔇 停止朗读</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🎙 Voice</source>
        <translation>🎙 语音</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>⏱ Speech Speed</source>
        <translation>⏱ 语速</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x（很慢）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x（慢）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x（正常）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x（快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x（较快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x（很快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x（两倍速）</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF 报告 / 打印...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 导出带注释的 GenBank（.gbk）...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>👁 Hide Restriction Sites</source>
        <translation>👁 隐藏酶切位点</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>👁 Show Restriction Sites</source>
        <translation>👁 显示酶切位点</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Select Enzymes to Display...</source>
        <translation>⚙ 选择要显示的酶...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 虚拟凝胶...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✂️ Trim Vector Primers (M13/T7/SP6)</source>
        <translation>✂️ 修剪载体引物（M13/T7/SP6）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🔄 Revert to Forward Strand</source>
        <translation>🔄 恢复为正链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🔄 Convert to Reverse Complement</source>
        <translation>🔄 转换为反向互补</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>❌ Delete Track</source>
        <translation>❌ 删除轨道</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>%1%2%3 (%4 strand), %5 bp</source>
        <translation>%1%2%3（%4 链），%5 bp</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>feature %1</source>
        <translation>注释 %1</translation>
    </message>
    <message>
        <location line="+230"/>
        <source>5&apos;-%1-3&apos; (%2 nt)</source>
        <translation>5&apos;-%1-3&apos; (%2 nt)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 %2..%3, %4 strand</source>
        <translation>%1 %2..%3，%4 链</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exact match</source>
        <translation>完全匹配</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n mismatch(es)</source>
        <translation>
            <numerusform>%n 处错配</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)</source>
        <translation>Tm %1 °C（Na⁺ %2 mM，Mg²⁺ %3 mM，引物 %4 nM）</translation>
    </message>
    <message>
        <location line="+114"/>
        <source>ORF %1 on the reference
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>参考序列上的 ORF %1
%2..%3（%4 链）
%5 aa%6，%7 kDa</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ORF %1 on the consensus
%2..%3 (%4 strand)
%5 aa%6, %7 kDa</source>
        <translation>一致序列上的 ORF %1
%2..%3（%4 链）
%5 aa%6，%7 kDa</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>, partial (no stop codon before the end)</source>
        <translation>，不完整（末端之前没有终止密码子）</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Enter a position, a column (c1234) or a feature name.</source>
        <translation>请输入位置、列（c1234）或注释名称。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Column %1 is outside the alignment (1–%2).</source>
        <translation>第 %1 列在比对范围之外（1–%2）。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Position %1 is outside the reference (1–%2).</source>
        <translation>位置 %1 在参考序列范围之外（1–%2）。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position %1 is outside the consensus (1–%2).</source>
        <translation>位置 %1 在一致序列范围之外（1–%2）。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>«%1» is neither a position nor a feature of the reference.</source>
        <translation>“%1”既不是参考序列的位置，也不是其注释。</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Ref %1..%2</source>
        <translation>参考 %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref %1</source>
        <translation>参考 %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>col %1..%2</source>
        <translation>列 %1..%2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>col %1</source>
        <translation>列 %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bookmark added: %1</source>
        <translation>已添加书签：%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Bookmark removed: %1</source>
        <translation>已删除书签：%1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Select a range (or point at a column) to set a bookmark</source>
        <translation>选择一个区段（或指向一列）以设置书签</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>No bookmark here</source>
        <translation>此处没有书签</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bookmark Note</source>
        <translation>书签备注</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Bookmark %1 of %2: %3%4</source>
        <translation>书签 %1 / %2：%3%4</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+9"/>
        <source>No bookmarks</source>
        <translation>没有书签</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1 of %2 reads have no quality values: Q20 written</source>
        <translation>%1 / %2 条读段没有质量值：已写入 Q20</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>The PDF file could not be opened for writing.</source>
        <translation>无法打开 PDF 文件进行写入。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The image would be %1 × %2 pixels; select fewer columns or zoom out.</source>
        <translation>图像将为 %1 × %2 像素；请选择更少的列或缩小视图。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not enough memory for the image.</source>
        <translation>内存不足，无法生成图像。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The PNG file could not be written.</source>
        <translation>无法写入 PNG 文件。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+37"/>
        <source>Export Selection as PDF</source>
        <translation>将所选区域导出为 PDF</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Export Selection as PNG (300 dpi)</source>
        <translation>将所选区域导出为 PNG（300 dpi）</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File:</source>
        <translation>文件：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the selected read (header rows and this read)</source>
        <translation>仅所选读段（标题行和该读段）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Columns %1–%2</source>
        <translation>第 %1–%2 列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No selection: the whole alignment</source>
        <translation>未选择：整个比对</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Export Selection as PNG</source>
        <translation>将所选区域导出为 PNG</translation>
    </message>
</context>
<context>
    <name>DifferencesTab</name>
    <message>
        <location filename="../differencestab.cpp" line="+45"/>
        <source>insertion</source>
        <translation>插入</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletion</source>
        <translation>缺失</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ambiguous</source>
        <translation>不确定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no coverage</source>
        <translation>无覆盖</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hide no-coverage</source>
        <translation>隐藏无覆盖区域</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide the regions of the reference that no read covers</source>
        <translation>隐藏没有任何读段覆盖的参考序列区域</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only in features</source>
        <translation>仅限注释内</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only differences inside the annotated features of the reference</source>
        <translation>只显示参考序列注释内部的差异</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export TSV...</source>
        <translation>导出 TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>复制</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the selected rows (or all shown rows) as tab-separated text</source>
        <translation>将所选行（或所有显示的行）复制为制表符分隔的文本</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Load a reference sequence (🎯 Load Reference Sequence) to see where the consensus differs from it: substitutions, insertions, deletions, ambiguous bases and regions without reads.</source>
        <translation>加载参考序列（🎯 加载参考序列...）以查看一致序列与其不同之处：替换、插入、缺失、不确定碱基和没有读段的区域。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Position</source>
        <translation>位置</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref</source>
        <translation>参考</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>一致序列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Depth</source>
        <translation>深度</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support +</source>
        <translation>支持 +</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Support −</source>
        <translation>支持 −</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>平均 Q</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cons Q</source>
        <translation>一致 Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Feature</source>
        <translation>注释</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Effect</source>
        <translation>影响</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in forward orientation that show the consensus allele</source>
        <translation>显示一致序列等位基因的正向读段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads in reverse orientation that show the consensus allele</source>
        <translation>显示一致序列等位基因的反向读段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mean Phred quality of these bases (deletion: of the neighbouring bases)</source>
        <translation>这些碱基的平均 Phred 质量（缺失：相邻碱基的）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus quality (the weight of the call minus its strongest rival)</source>
        <translation>一致序列质量（所选碱基的权重减去最强竞争者的权重）</translation>
    </message>
    <message numerus="yes">
        <location line="+35"/>
        <source>%n difference(s)</source>
        <translation>
            <numerusform>%n 处差异</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n uncovered region(s)</source>
        <translation>
            <numerusform>，%n 个无覆盖区域</numerusform>
        </translation>
    </message>
    <message>
        <location line="+53"/>
        <source> · %1 shown</source>
        <translation> · 已显示 %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+2"/>
        <source>Export Differences</source>
        <translation>导出差异</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>无法写入文件：
%1</translation>
    </message>
</context>
<context>
    <name>ExternalTools</name>
    <message>
        <location filename="../externaltools.cpp" line="+33"/>
        <source>bowtie2-align-s and bowtie2-build-s</source>
        <translation>bowtie2-align-s 和 bowtie2-build-s</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>primer3_core and its primer3_config folder</source>
        <translation>primer3_core 及其 primer3_config 文件夹</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>version 2.%1 or later is needed — update minimap2</source>
        <translation>需要 2.%1 或更高版本，请更新 minimap2</translation>
    </message>
    <message>
        <location line="+171"/>
        <location line="+22"/>
        <source>Could not read %1: %2</source>
        <translation>无法读取 %1：%2</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Could not read %1</source>
        <translation>无法读取 %1</translation>
    </message>
    <message>
        <location line="-146"/>
        <source>Could not replace %1 (is the program running?)</source>
        <translation>无法替换 %1（程序是否正在运行？）</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not copy %1 to %2</source>
        <translation>无法将 %1 复制到 %2</translation>
    </message>
    <message>
        <location line="+162"/>
        <source>The downloaded archive does not contain %1.</source>
        <translation>下载的压缩包中没有 %1。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The downloaded archive does not contain the folder %1.</source>
        <translation>下载的压缩包中没有 %1 文件夹。</translation>
    </message>
    <message>
        <location line="-177"/>
        <source>Could not create %1</source>
        <translation>无法创建 %1</translation>
    </message>
    <message>
        <location line="+196"/>
        <source>No download is available for %1.</source>
        <translation>%1 没有可用的下载。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only https downloads are allowed.</source>
        <translation>只允许通过 https 下载。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data folder of ChromaZ is not available.</source>
        <translation>ChromaZ 的数据文件夹不可用。</translation>
    </message>
    <message>
        <location line="-45"/>
        <location line="+50"/>
        <source>Could not create a temporary folder: %1</source>
        <translation>无法创建临时文件夹：%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Downloading %1 %2…</source>
        <translation>正在下载 %1 %2…</translation>
    </message>
    <message>
        <location line="-185"/>
        <source>The download failed. Check the internet connection.
%1</source>
        <translation>下载失败。请检查网络连接。
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). Download the package in a browser from %1 instead, unpack it and choose its folder with Browse.</source>
        <translation>下载需要 Windows 自带的 curl.exe 和 tar.exe（Windows 10 1803 版或更高版本）。也可以在浏览器中从 %1 下载软件包，解压后用“浏览”选择其文件夹。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The download needs the curl and tar programs of the system. Install them, or download the package in a browser from %1, unpack it and choose its folder with Browse.</source>
        <translation>下载需要系统程序 curl 和 tar。请安装它们，或在浏览器中从 %1 下载软件包，解压后用“浏览”选择其文件夹。</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>The list of plugins could not be read: %1</source>
        <translation>无法读取插件列表：%1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>unknown format — a newer version of ChromaZ is needed</source>
        <translation>未知格式——需要更新版本的 ChromaZ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bad release name</source>
        <translation>发布名称无效</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>no %1 package for this system</source>
        <translation>没有适用于此系统的 %1 软件包</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>bad entry for %1</source>
        <translation>%1 的条目无效</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not in the list</source>
        <translation>列表中没有 %1</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Checking the downloaded file…</source>
        <translation>正在检查下载的文件…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). Nothing was installed.</source>
        <translation>下载的文件已损坏或不是预期的文件（SHA-256 为 %1 而不是 %2）。未安装任何内容。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unpacking…</source>
        <translation>正在解压…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not create a temporary folder.</source>
        <translation>无法创建临时文件夹。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not unpack the archive.
%1</source>
        <translation>无法解压压缩包。
%1</translation>
    </message>
</context>
<context>
    <name>ExternalToolsDialog</name>
    <message>
        <location filename="../externaltoolsdialog.cpp" line="+21"/>
        <location line="+130"/>
        <source>External Tools</source>
        <translation>外部程序</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>ChromaZ can run these programs, but does not include them: they are separate third-party software under their own licences.</source>
        <translation>ChromaZ 可以运行这些程序，但不包含它们：它们是第三方的独立程序，有各自的许可证。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;home page&lt;/a&gt;&lt;/small&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;small&gt;%2 · &lt;a href=&quot;%3&quot;&gt;主页&lt;/a&gt;&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>浏览...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder that contains %1</source>
        <translation>选择包含以下文件的文件夹：%1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the chosen folder and search the usual places again</source>
        <translation>忘记所选文件夹，重新在常用位置中查找</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the ChromaZ data folder. Or choose the folder that contains %1 with Browse.</source>
        <translation>由 ChromaZ-plugins 项目从未修改的源代码构建，解压到 ChromaZ 数据文件夹。也可以用“浏览”选择包含 %1 的文件夹。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>由 ChromaZ-plugins 项目从未修改的源代码构建。也可以用 Homebrew 安装：&lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>⬇ Download %1...</source>
        <translation>⬇ 下载 %1...</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Install with Homebrew: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>用 Homebrew 安装：&lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>由 ChromaZ-plugins 项目从未修改的源代码构建。也可以用软件包管理器安装：&lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install with the package manager: &lt;code&gt;%1&lt;/code&gt;</source>
        <translation>用软件包管理器安装：&lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Download the %1 plugin for this system from the ChromaZ-plugins project and unpack it into
%2</source>
        <translation>从 ChromaZ-plugins 项目下载适用于此系统的 %1 插件并解压到
%2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;b&gt;%1 is needed for the selected alignment algorithm.&lt;/b&gt;</source>
        <translation>&lt;b&gt;所选比对算法需要 %1。&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ Version %1: %2&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#e65100&quot;&gt;⚠ 版本 %1：%2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ Installed%1&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#2e7d32&quot;&gt;✔ 已安装%1&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> — version %1</source>
        <translation> — 版本 %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&quot;color:#c62828&quot;&gt;✖ Not found&lt;/span&gt;</source>
        <translation>&lt;span style=&quot;color:#c62828&quot;&gt;✖ 未找到&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 not found</source>
        <translation>未找到 %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Folder with %1</source>
        <translation>%1 所在文件夹</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 not found in %2.</source>
        <translation>在 %2 中未找到 %1。</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Download %1</source>
        <translation>下载 %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Download</source>
        <translation>下载</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Downloading %1…</source>
        <translation>正在下载 %1…</translation>
    </message>
    <message>
        <location line="-66"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Looking for the latest %1 plugin…</source>
        <translation>正在查找最新的 %1 插件…</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Download %1 %2 (%3 MB)?</source>
        <translation>下载 %1 %2（%3 MB）？</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From
%1

%2 is third-party software, not part of ChromaZ, licensed under %3. This build was made by the ChromaZ-plugins project from the unmodified sources, which are published in the same release. It will be put into
%4</source>
        <translation>来源：
%1

%2 是第三方软件，不属于 ChromaZ，许可证为 %3。此构建由 ChromaZ-plugins 项目从未修改的源代码制作，源代码发布在同一版本中。它将放在
%4</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>%1 %2 is installed in
%3</source>
        <translation>%1 %2 已安装到
%3</translation>
    </message>
</context>
<context>
    <name>GelWidget</name>
    <message>
        <location filename="../virtualgel.cpp" line="+72"/>
        <source>Ladder</source>
        <translation>分子量标准</translation>
    </message>
</context>
<context>
    <name>LabCalcDialog</name>
    <message>
        <location filename="../labcalcdialog.cpp" line="+80"/>
        <source>Lab Calculators</source>
        <translation>实验计算器</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Sequence (optional): without it the mass is estimated from the length</source>
        <translation>序列（可选）：没有序列时按长度估算质量</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sequence:</source>
        <translation>序列：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Used when no sequence is entered</source>
        <translation>未输入序列时使用</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Length:</source>
        <translation>长度：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Single-stranded DNA</source>
        <translation>单链 DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Double-stranded DNA</source>
        <translation>双链 DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Single-stranded RNA</source>
        <translation>单链 RNA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecule:</source>
        <translation>分子：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>5&apos;-OH (synthetic oligo)</source>
        <translation>5&apos;-OH（合成寡核苷酸）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-phosphate</source>
        <translation>5&apos;-磷酸</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>5&apos;-triphosphate (transcribed RNA)</source>
        <translation>5&apos;-三磷酸（转录的 RNA）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only with a sequence; the estimate from the length assumes 5&apos;-phosphates</source>
        <translation>仅在有序列时可用；按长度估算时假定为 5&apos;-磷酸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5&apos; end:</source>
        <translation>5&apos; 端：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ε260 by base composition (single strands)</source>
        <translation>按碱基组成计算 ε260（单链）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>38 µg per OD (ssDNA; Cavaluzzi &amp; Borer 2004)</source>
        <translation>每 OD 38 µg（ssDNA；Cavaluzzi &amp; Borer 2004）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)</source>
        <translation>平均：每 OD 50 / 33 / 40 µg（dsDNA / ssDNA / RNA）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ε260 from the spec sheet</source>
        <translation>规格单上的 ε260</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ε260 from the oligonucleotide&apos;s spec sheet (nearest-neighbour values are not calculated here)</source>
        <translation>寡核苷酸规格单上的 ε260（这里不计算最近邻值）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ε260 from the spec sheet:</source>
        <translation>规格单上的 ε260：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>copies</source>
        <translation>拷贝</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert:</source>
        <translation>换算：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table «DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5&apos;-OH: − 79.9799, 5&apos;-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with 7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.</source>
        <translation>质量：核苷单磷酸的平均质量（与 Biopython 和 Thermo Fisher 表格“DNA and RNA Molecular Weights and Conversions”相同）：Σ NMP − (n − 1)·18.0153；5&apos;-OH：− 79.9799，5&apos;-三磷酸：+ 2·79.9799；双链 = 两条链之和；不确定碱基 — 取平均。按长度：ssDNA 308.95·N + 18.02，dsDNA 617.89·N + 36.03，RNA 321.44·N + 18.02。按组成计算 ε260（ATDBio）：DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000，RNA 用 7.2·C 和 9.9·U。1 OD = 10⁶/ε nmol；拷贝数 = ng·10⁻⁹·6.02214076·10²³ / M。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Amount &amp;&amp; Copies</source>
        <translation>用量与拷贝数</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Insert : vector molar ratio</source>
        <translation>插入片段 : 载体的摩尔比</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+30"/>
        <source>Vector:</source>
        <translation>载体：</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Vector length:</source>
        <translation>载体长度：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Insert length:</source>
        <translation>插入片段长度：</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+28"/>
        <source>Insert : vector:</source>
        <translation>插入片段 : 载体：</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>ng insert = ng vector · (insert length / vector length) · (insert : vector). Use the amounts recommended for your ligase kit.</source>
        <translation>插入片段 ng = 载体 ng · (插入片段长度 / 载体长度) · (插入片段 : 载体)。请使用您的连接酶试剂盒推荐的用量。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ligation</source>
        <translation>连接</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fragment</source>
        <translation>片段</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (bp)</source>
        <translation>长度 (bp)</translation>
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
        <translation>载体</translation>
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
        <translation>体积 (µl)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add Fragment</source>
        <translation>添加片段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>删除</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the ratio. The defaults are editable numbers, not the recommendations of a particular kit.</source>
        <translation>pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03)；每个插入片段的量为载体用量 × 比例。默认值只是可编辑的数字，不是某个试剂盒的推荐值。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+395"/>
        <source>Insert %1</source>
        <translation>插入片段 %1</translation>
    </message>
    <message>
        <location line="-388"/>
        <source>Assembly</source>
        <translation>组装</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>dsDNA (50 µg/ml per A260)</source>
        <translation>dsDNA（每 A260 50 µg/ml）</translation>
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
        <translation>其他</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33</source>
        <translation>Thermo Fisher 参考表中 ssDNA 为 37；NanoDrop 软件使用 33</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Dilution factor:</source>
        <translation>稀释倍数：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nucleic acid:</source>
        <translation>核酸：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Factor:</source>
        <translation>系数：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, ≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.</source>
        <translation>浓度 = A260 · 系数 · 稀释倍数（1 cm 光程）。纯度：260/280 ≈ 1.8 — 纯 DNA，≈ 2.0 — RNA；260/230 通常为 2.0–2.2。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Absorbance</source>
        <translation>吸光度</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>C1 (stock)</source>
        <translation>C1（储液）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V1 (stock volume)</source>
        <translation>V1（储液体积）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>C2 (final)</source>
        <translation>C2（终浓度）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>V2 (final volume)</source>
        <translation>V2（终体积）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Calculate:</source>
        <translation>计算：</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.</source>
        <translation>C1·V1 = C2·V2：C1 和 C2 单位相同，V1 和 V2 单位相同。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Concentration:</source>
        <translation>浓度：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume:</source>
        <translation>体积：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight:</source>
        <translation>分子量：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).</source>
        <translation>称量质量：g = M (mol/l) · V (l) · MW (g/mol)。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dilution &amp;&amp; Molarity</source>
        <translation>稀释与摩尔浓度</translation>
    </message>
    <message>
        <location line="+7"/>
        <source> cells/ml per OD</source>
        <translation> 细胞/ml 每 OD</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cells per OD600:</source>
        <translation>每 OD600 的细胞数：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E. coli: about 8·10⁸ cells/ml at OD600 = 1. The factor is approximate and depends on the spectrophotometer and the strain: calibrate it with plate counts.</source>
        <translation>大肠杆菌（E. coli）：OD600 = 1 时约为 8·10⁸ 个细胞/ml。该系数是近似值，与分光光度计和菌株有关：请用平板计数校准。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>📋 Copy Results</source>
        <translation>📋 复制结果</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the results of this tab as tab-separated text</source>
        <translation>将本选项卡的结果复制为制表符分隔的文本</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The sequence has characters that are not IUPAC nucleotide codes.</source>
        <translation>序列含有不是 IUPAC 核苷酸代码的字符。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length (from the sequence)</source>
        <translation>长度（按序列）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>长度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Molecular weight</source>
        <translation>分子量</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> (estimate)</source>
        <translation> （估计值）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ε260 by composition needs the sequence of a single strand; choose another OD260 method.</source>
        <translation>按组成计算 ε260 需要单链序列；请选择其他 OD260 方法。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>38 µg per OD applies to single-stranded DNA.</source>
        <translation>每 OD 38 µg 只适用于单链 DNA。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter ε260 from the spec sheet.</source>
        <translation>请输入规格单上的 ε260。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>For 100 µM, per OD260</source>
        <translation>配成 100 µM，每 OD260</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Mass</source>
        <translation>质量</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Amount</source>
        <translation>用量</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copies (molecules)</source>
        <translation>拷贝数（分子数）</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Insert needed</source>
        <translation>所需插入片段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vector : insert by mass</source>
        <translation>载体 : 插入片段（质量）</translation>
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
        <translation>%1 pmol，%2 µl</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Total</source>
        <translation>合计</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark exactly one fragment as the vector.</source>
        <translation>请只将一个片段标记为载体。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Concentration</source>
        <translation>浓度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (≈ 1.8 pure DNA, ≈ 2.0 RNA)</source>
        <translation>  （≈ 1.8 纯 DNA，≈ 2.0 RNA）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>  (usually 2.0–2.2)</source>
        <translation>  （通常 2.0–2.2）</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fill in the other three values (the divisor must not be 0).</source>
        <translation>请填写其他三个值（除数不能为 0）。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Weigh</source>
        <translation>称量</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cells</source>
        <translation>细胞数</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> per ml</source>
        <translation> 每 ml</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../alignjob.cpp" line="-585"/>
        <location filename="../mainwindow.cpp" line="+79"/>
        <source>Overlap (CAP3-style)</source>
        <translation>重叠法（类似 CAP3）</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Gotoh (Affine)</source>
        <translation>Gotoh（仿射）</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../mainwindow.cpp" line="+3"/>
        <source>Seed &amp; Extend (BLAST-like)</source>
        <translation>种子延伸法（类似 BLAST）</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../mainwindow.cpp" line="+1"/>
        <source>Banded DP</source>
        <translation>带状动态规划</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../mainwindow.cpp" line="+2"/>
        <source>Clustal-style</source>
        <translation>类似 Clustal</translation>
    </message>
    <message>
        <location filename="../mainwindow.cpp" line="-7"/>
        <source>Overlap (CAP3-style, Sanger default)</source>
        <translation>重叠法（类似 CAP3，Sanger 默认）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Affine-Gap Block (Gotoh)</source>
        <translation>仿射空位分块法（Gotoh）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needleman-Wunsch (Global)</source>
        <translation>Needleman-Wunsch（全局）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Needleman-Wunsch</source>
        <translation>Needleman-Wunsch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smith-Waterman (Local)</source>
        <translation>Smith-Waterman（局部）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Smith-Waterman</source>
        <translation>Smith-Waterman</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Seed &amp;&amp; Extend (BLAST-like)</source>
        <translation>种子延伸法（类似 BLAST）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Banded DP (Global)</source>
        <translation>带状动态规划（全局）</translation>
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
        <translation>内置，类似 Clustal</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>Bowtie 2 (reference)</source>
        <translation>Bowtie 2（参考序列）</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+0"/>
        <source>minimap2 (reference)</source>
        <translation>minimap2（参考序列）</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>from %1</source>
        <translation>来自 %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+1624"/>
        <source>ChromaZ — Sanger Alignment &amp; Contig Editor</source>
        <translation>ChromaZ — Sanger 比对与重叠群编辑器</translation>
    </message>
    <message>
        <location line="-1594"/>
        <source>Match %1 of %2</source>
        <translation>第 %1 个匹配，共 %2 个</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>没有匹配</translation>
    </message>
    <message>
        <location line="+38"/>
        <location line="+1740"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location line="-1733"/>
        <source>Aligning…</source>
        <translation>正在比对…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment cancelled</source>
        <translation>比对已取消</translation>
    </message>
    <message>
        <location line="+0"/>
        <source> · alignment cancelled</source>
        <translation> · 比对已取消</translation>
    </message>
    <message>
        <location line="+1"/>
        <source> · alignment complete</source>
        <translation> · 比对完成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment complete</source>
        <translation>比对完成</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Alignment complete: </source>
        <translation>比对完成： </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Alignment failed</source>
        <translation>比对失败</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Alignment</source>
        <translation>比对</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Session autosaved</source>
        <translation>会话已自动保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Autosave failed: </source>
        <translation>自动保存失败： </translation>
    </message>
    <message>
        <location line="+282"/>
        <source>📂 Open Sequencing Files...</source>
        <translation>📂 打开文件...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Load Reference Sequence...</source>
        <translation>🎯 加载参考序列...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT</source>
        <translation>从 FASTA/GenBank/SnapGene/TXT 设置自定义参考序列</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🗑 Clear Workspace</source>
        <translation>🗑 全部清空</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all loaded tracks and sequences, reset workspace</source>
        <translation>删除所有已加载的轨道和序列，重置工作区</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📁 Open Project (.ChromaZ)...</source>
        <translation>📁 打开项目（.ChromaZ）...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project (.ChromaZ)</source>
        <translation>💾 保存项目（.ChromaZ）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Consensus FASTA...</source>
        <translation>📄 导出一致序列 FASTA...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export Consensus FASTA</source>
        <translation>导出一致序列 FASTA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export FASTA</source>
        <translation>导出 FASTA</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1675"/>
        <source>Nothing was exported: there is no consensus sequence or the file could not be written:
</source>
        <translation>未导出任何内容：没有一致序列，或无法写入文件：
</translation>
    </message>
    <message>
        <location line="-1672"/>
        <source>📥 Export Annotated GenBank (.gbk)...</source>
        <translation>📥 导出带注释的 GenBank（.gbk）...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖼 Export View PNG...</source>
        <translation>🖼 将视图导出为 PNG...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View Image</source>
        <translation>导出视图图像</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Export View PNG</source>
        <translation>将视图导出为 PNG</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The view could not be exported (the image may be too large — zoom out and try again):
</source>
        <translation>无法导出视图（图像可能太大 — 请缩小视图后重试）：
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧬 Export Aligned Reads (gapped FASTA)...</source>
        <translation>🧬 导出比对后的读段（带空位的 FASTA）...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTA)...</source>
        <translation>📄 导出读段（FASTA）...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Reads (FASTQ)...</source>
        <translation>📄 导出读段（FASTQ）...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📄 Export Consensus (FASTQ)...</source>
        <translation>📄 导出一致序列（FASTQ）...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The consensus without gaps, with the quality of each base (quality-weighted consensus)</source>
        <translation>不含空位的一致序列，带每个碱基的质量（按质量加权的一致序列）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📈 Export Edited Trace (SCF)...</source>
        <translation>📈 导出编辑后的色谱图（SCF）...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected read (or all reads into a folder) as SCF v3 with the edits and trimming</source>
        <translation>将所选读段（或所有读段到一个文件夹）导出为 SCF v3，包含编辑和修剪</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📄 Export Selection as PDF...</source>
        <translation>📄 将所选区域导出为 PDF...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selected columns (or the whole alignment) as a vector PDF</source>
        <translation>将所选列（或整个比对）导出为矢量 PDF</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🖼 Export Selection as PNG (300 dpi)...</source>
        <translation>🖼 将所选区域导出为 PNG（300 dpi）...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🖨 Print &amp;&amp; Export PDF Report...</source>
        <translation>🖨 PDF 报告 / 打印...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>❌ Exit</source>
        <translation>❌ 退出</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↩ Undo</source>
        <translation>↩ 撤销</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>↪ Redo</source>
        <translation>↪ 重做</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📋 Copy Sequence</source>
        <translation>📋 复制序列</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>▭ Select Whole Sequence</source>
        <translation>▭ 选择整条序列</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select the whole read, consensus or reference with the selection (without a selection, the consensus)</source>
        <translation>选择包含选区的整条读段、共有序列或参考序列（没有选区时选择共有序列）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🖼 Copy Selection as Image</source>
        <translation>🖼 将所选区域复制为图像</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Find Sequence...</source>
        <translation>🔍 查找序列...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>◀ Find</source>
        <translation>◀ 查找</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find previous occurrence</source>
        <translation>查找上一个匹配</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match IUPAC codes</source>
        <translation>匹配 IUPAC 代码</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Codes such as R, Y or N in the query match the bases they stand for</source>
        <translation>查询中的 R、Y、N 等代码匹配它们所代表的碱基</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein (translated)</source>
        <translation>蛋白质（翻译）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)</source>
        <translation>在参考序列和一致序列的六个读码框中查找氨基酸序列（X — 任意氨基酸）</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mismatches: %1</source>
        <translation>错配数：%1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>⤵ Go to...</source>
        <translation>⤵ 转到...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)</source>
        <translation>转到参考序列（或一致序列）的位置、列（c1234）或注释（Ctrl+G）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔖 Bookmark</source>
        <translation>🔖 书签</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)</source>
        <translation>在所选区域或光标所在列设置或删除书签（Ctrl+B）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📝 Edit Bookmark Note...</source>
        <translation>📝 编辑书签备注...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next Bookmark</source>
        <translation>下一个书签</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Previous Bookmark</source>
        <translation>上一个书签</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔖 Bookmarks Tab</source>
        <translation>🔖 “书签”选项卡</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find ▶</source>
        <translation>查找 ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next occurrence</source>
        <translation>查找下一个匹配</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SNP ▶</source>
        <translation>SNP ▶</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to next Single Nucleotide Polymorphism</source>
        <translation>跳到下一个单核苷酸多态性</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>◀ SNP</source>
        <translation>◀ SNP</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to previous Single Nucleotide Polymorphism</source>
        <translation>跳到上一个单核苷酸多态性</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔵 Point Heteroplasmy (Double Peaks)</source>
        <translation>🔵 点异质性（双峰）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🔵 Heteroplasmy</source>
        <translation>🔵 异质性</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan (PHFinder method); the arrow opens settings and the report</source>
        <translation>在色谱图中查找双峰（点异质性）并用青色标出（PHFinder 方法）；箭头打开设置和报告</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Heteroplasmy: double peaks in %n column(s)</source>
        <translation>
            <numerusform>异质性：%n 列中有双峰</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⚙ Heteroplasmy Settings...</source>
        <translation>⚙ 异质性设置...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Detection thresholds (MR, SR, AQ) and the reference region to analyse</source>
        <translation>检测阈值（MR、SR、AQ）和要分析的参考序列区域</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📋 Heteroplasmy Report...</source>
        <translation>📋 异质性报告...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Table of double peaks per read, with TSV export</source>
        <translation>按读段列出的双峰表，可导出为 TSV</translation>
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
        <translation>✂ 按质量修剪</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>⚙ Trim Settings...</source>
        <translation>⚙ 修剪设置...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How «Trim Low Quality» trims read ends; trimming of reads when loading</source>
        <translation>“按质量修剪”如何修剪读段两端；加载时修剪读段</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✂ Trim Vector Primers</source>
        <translation>✂ 修剪引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends</source>
        <translation>从读段两端修剪引物库中显示的引物（M13、T7、SP6、pGEX…）</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍+ Bases</source>
        <translation>🔍+ 宽度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase nucleotide base width spacing</source>
        <translation>增大碱基宽度</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍- Bases</source>
        <translation>🔍- 宽度</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease nucleotide base width spacing</source>
        <translation>减小碱基宽度</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📈+ Peaks</source>
        <translation>📈+ 峰高</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase chromatogram peak height amplitude</source>
        <translation>增大色谱图峰高</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📉- Peaks</source>
        <translation>📉- 峰高</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease chromatogram peak height amplitude</source>
        <translation>减小色谱图峰高</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕+ Row Height</source>
        <translation>↕+ 行高</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase the vertical row height of each track</source>
        <translation>增大每条轨道的行高</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>↕- Row Height</source>
        <translation>↕- 行高</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease the vertical row height of each track</source>
        <translation>减小每条轨道的行高</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔄 Reset Zoom</source>
        <translation>🔄 重置缩放</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset peak height, row height, and horizontal spacing to defaults</source>
        <translation>将峰高、行高和碱基宽度恢复为默认值</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🔤 Bases Only</source>
        <translation>🔤 仅显示碱基</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide the chromatograms and show only the base letters; press again to show them</source>
        <translation>隐藏色谱图，只显示碱基字母；再次点击即可重新显示</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>🏷 Features</source>
        <translation>🏷 注释</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+1531"/>
        <source>📋 Differences</source>
        <translation>📋 差异</translation>
    </message>
    <message>
        <location line="-1529"/>
        <source>📋 Export Differences TSV...</source>
        <translation>📋 导出差异（TSV）...</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+318"/>
        <location line="+1209"/>
        <source>🎯 Primers</source>
        <translation>🎯 引物</translation>
    </message>
    <message>
        <location line="-1524"/>
        <source>Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)</source>
        <translation>显示或隐藏引物库中引物的结合位点（在参考序列上；没有参考序列时在一致序列上）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎯 Primers Tab</source>
        <translation>🎯 “引物”选项卡</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>📥 Import Primers FASTA...</source>
        <translation>📥 导入引物（FASTA）...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm 条件...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Salt and primer concentrations for the nearest-neighbor Tm</source>
        <translation>最近邻法 Tm 所用的盐浓度和引物浓度</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Design Primers...</source>
        <translation>🛠 设计引物...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design PCR or sequencing primers for the selection, or check library primers, with Primer3 (a separate program: Alignment → External Tools)</source>
        <translation>用 Primer3（一个独立程序：比对 → 外部程序）为所选区域设计 PCR 或测序引物，或检查引物库中的引物</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🛠 Sequencing Primers for Weak Regions...</source>
        <translation>🛠 弱区域测序引物...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Design sequencing primers (Primer3) to cover the consensus regions read by fewer than 2 reads or with a mean quality below Q20</source>
        <translation>设计测序引物（Primer3），覆盖读段少于 2 条或平均质量低于 Q20 的一致序列区域</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🧮 Calculators</source>
        <translation>🧮 计算器</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600 (the selected sequence is filled in)</source>
        <translation>实验计算器：核酸用量与拷贝数、连接、组装、吸光度、稀释与摩尔浓度、OD600（自动填入所选序列）</translation>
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
        <translation>显示或隐藏参考序列和一致序列的 ORF 箭头（ORF A 和 ORF B 字母行保留）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>➡ ORF Arrows (Ref)</source>
        <translation>➡ ORF 箭头（参考）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>➡ ORF Arrows (Cons)</source>
        <translation>➡ ORF 箭头（一致）</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+1498"/>
        <source>🌳 Tree</source>
        <translation>🌳 系统树</translation>
    </message>
    <message>
        <location line="-1497"/>
        <source>Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel</source>
        <translation>在分析面板中显示重叠群读段的系统发育树（邻接法或 UPGMA）</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>➡ ORFs Tab</source>
        <translation>➡ “ORF”选项卡</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Min ORF Length...</source>
        <translation>最小 ORF 长度...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Minimum ORF Length</source>
        <translation>最小 ORF 长度</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shortest ORF to list and draw (amino acids):</source>
        <translation>要列出和绘制的最短 ORF（氨基酸数）：</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF A (Ref)</source>
        <translation>ORF A（参考）</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ORF B (Cons)</source>
        <translation>ORF B（一致）</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✂ Restriction Sites</source>
        <translation>✂ 酶切位点</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>⚙ Select Enzymes...</source>
        <translation>⚙ 选择酶...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose which restriction enzymes to show or hide</source>
        <translation>选择要显示或隐藏的限制性内切酶</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>IUPAC Ambiguity</source>
        <translation>IUPAC 代码</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Quality-weighted</source>
        <translation>按质量加权</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read bases vote with their Phred quality; close calls become N (like CAP3)</source>
        <translation>读段碱基按其 Phred 质量投票；票数接近时记为 N（与 CAP3 相同）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Majority</source>
        <translation>多数</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Each read base is one vote</source>
        <translation>每个读段碱基算一票</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🔄 Auto RC</source>
        <translation>🔄 自动反向互补</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically orient complementary reads to match reference strand</source>
        <translation>自动将互补读段调整到参考序列的链方向</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>✖ Remove Reference (Auto Contig)</source>
        <translation>✖ 移除参考序列（自动重叠群）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✖ Remove Reference</source>
        <translation>✖ 移除参考序列</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧩 Split into Contigs</source>
        <translation>🧩 拆分为重叠群</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧩 Split</source>
        <translation>🧩 拆分</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🧰 External Tools...</source>
        <translation>🧰 外部程序...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧰 External Tools</source>
        <comment>toolbar: shorter if needed</comment>
        <translation>🧰 外部程序</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bowtie 2, minimap2 and Primer3: status, location and how to install them</source>
        <translation>Bowtie 2、minimap2 和 Primer3：状态、位置及安装方法</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>🌐 BLASTn</source>
        <translation>🌐 BLASTn</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send selected region to NCBI BLASTn in web browser</source>
        <translation>在网页浏览器中将所选区域发送到 NCBI BLASTn</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>📊 Properties</source>
        <translation>📊 性质</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity</source>
        <translation>显示 GC 曲线、估计 Tm、分子量和 Kyte-Doolittle 疏水性</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔊 Read Aloud</source>
        <translation>🔊 朗读</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔇 Stop</source>
        <translation>🔇 停止</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>💾 Save Project As...</source>
        <translation>💾 项目另存为...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🧫 Virtual Gel...</source>
        <translation>🧫 虚拟凝胶...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Simulate an agarose gel of the consensus digested with the selected restriction enzymes</source>
        <translation>模拟用所选限制性内切酶酶切一致序列后的琼脂糖凝胶</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⌨ Command-line options...</source>
        <translation>⌨ 命令行选项...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ℹ About ChromaZ...</source>
        <translation>ℹ 关于 ChromaZ...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Qt...</source>
        <translation>关于 Qt...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;File</source>
        <translation>文件(&amp;F)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🕘 Open Recent</source>
        <translation>🕘 最近打开</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+220"/>
        <source>📤 Export</source>
        <translation>📤 导出</translation>
    </message>
    <message>
        <location line="-201"/>
        <source>&amp;Edit</source>
        <translation>编辑(&amp;E)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>🔧 Search Options</source>
        <translation>🔧 查找选项</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;View</source>
        <translation>视图(&amp;V)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>☰ Header Rows</source>
        <translation>☰ 标题行</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>&amp;Alignment</source>
        <translation>比对(&amp;A)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>🧬 Algorithm</source>
        <translation>🧬 算法</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚙ minimap2 Preset</source>
        <translation>⚙ minimap2 预设</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚖ Consensus</source>
        <translation>⚖ 一致序列</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Analysis</source>
        <translation>分析(&amp;N)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>&amp;Speech</source>
        <translation>语音(&amp;S)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>🎙 Select Voice</source>
        <translation>🎙 选择语音</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>⏱ Speed Presets</source>
        <translation>⏱ 语速</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>0.5x (Very Slow)</source>
        <translation>0.5x（很慢）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0.75x (Slow)</source>
        <translation>0.75x（慢）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.0x (Normal)</source>
        <translation>1.0x（正常）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.25x (Fast)</source>
        <translation>1.25x（快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.5x (Faster)</source>
        <translation>1.5x（较快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1.75x (Very Fast)</source>
        <translation>1.75x（很快）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>2.0x (Double Speed)</source>
        <translation>2.0x（两倍速）</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&amp;Help</source>
        <translation>帮助(&amp;H)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>🌐 Language</source>
        <translation>🌐 语言</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System default (%1)</source>
        <translation>系统默认（%1）</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The new language of the interface is used after ChromaZ is restarted.</source>
        <translation>新的界面语言将在重新启动 ChromaZ 后生效。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>File &amp; Project</source>
        <translation>文件与项目</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Export the consensus, the alignment, the reads, traces, images and tables</source>
        <translation>导出一致序列、比对、读段、色谱图、图像和表格</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Language of the interface (the new language is used after a restart)</source>
        <translation>界面语言（新语言在重新启动后生效）</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alignment &amp; Assembly</source>
        <translation>比对与组装</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Algo: </source>
        <translation> 算法： </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select pairwise alignment algorithm</source>
        <translation>选择双序列比对算法</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Preset: </source>
        <translation> 预设： </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads</source>
        <translation>minimap2 预设（-x）：map-ont 适用于 Sanger 和 Nanopore 读段</translation>
    </message>
    <message>
        <location line="+17"/>
        <source> Min Id%: </source>
        <translation> 最小一致度%： </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum identity threshold to include read into contig</source>
        <translation>读段纳入重叠群的最小一致度阈值</translation>
    </message>
    <message>
        <location line="+16"/>
        <source> Code: </source>
        <translation> 密码表： </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Genetic Code Translation Table</source>
        <translation>用于翻译的遗传密码表</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Standard</source>
        <translation>标准</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Vertebrate Mito</source>
        <translation>脊椎动物线粒体</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bacterial/Plastid</source>
        <translation>细菌/质体</translation>
    </message>
    <message>
        <location line="+9"/>
        <source> Refine: </source>
        <translation> 优化： </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)</source>
        <translation>一致序列优化轮数：将所有读段重新比对到上一轮的一致序列（0 = 关闭）</translation>
    </message>
    <message>
        <location line="+8"/>
        <source> Threads: </source>
        <translation> 线程： </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Worker threads for read alignment (auto = number of CPU cores)</source>
        <translation>比对读段的工作线程数（auto = CPU 核心数）</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>View &amp; Zoom</source>
        <translation>视图与缩放</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Edit &amp; Navigation</source>
        <translation>编辑与导航</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+807"/>
        <source>Find bases...</source>
        <translation>查找碱基...</translation>
    </message>
    <message>
        <location line="-796"/>
        <source>Search options: IUPAC codes, mismatches, protein</source>
        <translation>查找选项：IUPAC 代码、错配、蛋白质</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Analysis &amp; Tools</source>
        <translation>分析与工具</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Results &amp; Annotations</source>
        <translation>结果与注释</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Text-to-Speech Controls</source>
        <translation>朗读控制</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Load Reference Sequence</source>
        <translation>加载参考序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;Text (*.txt);;All Files (*)</source>
        <translation>序列文件 (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;SnapGene (*.dna);;文本 (*.txt);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+5"/>
        <source>Load Reference</source>
        <translation>加载参考序列</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not extract a valid sequence from the selected file.</source>
        <translation>无法从所选文件中提取有效序列。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not read the reference file:
</source>
        <translation>无法读取参考序列文件：
</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The reference is %1 bp long; ChromaZ supports references up to %2 bp.</source>
        <translation>参考序列长 %1 bp；ChromaZ 支持最长 %2 bp 的参考序列。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Reference loaded: %1 (%2 bp%3%4%5)</source>
        <translation>已加载参考序列：%1（%2 bp%3%4%5）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, circular</source>
        <translation>，环状</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, %1 features</source>
        <translation>，%1 个注释</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>, %n primer(s) added to the library</source>
        <translation>
            <numerusform>，已向引物库添加 %n 个引物</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear Workspace</source>
        <translation>清空工作区</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Are you sure you want to remove all loaded tracks and reset the alignment view?</source>
        <translation>确定要删除所有已加载的轨道并重置比对视图吗？</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>About ChromaZ</source>
        <translation>关于 ChromaZ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger Chromatogram Alignment &amp; Contig Editor&lt;/b&gt;&lt;/p&gt;&lt;p&gt;High-performance cross-platform application for Sanger trace inspection, contig assembly, restriction mapping, and sequence analysis.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Author:&lt;/b&gt; Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub:&lt;/b&gt; &lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;Released under the MIT License.&lt;/p&gt;&lt;hr&gt;&lt;p&gt;Built with &lt;b&gt;Qt %2&lt;/b&gt; (LGPL-3.0, see Help → About Qt).&lt;/p&gt;&lt;p&gt;Restriction enzyme data: &lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;, a free and independent resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;).&lt;/p&gt;&lt;p&gt;Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs that ChromaZ only runs; they are not part of ChromaZ.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ChromaZ v%1&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Sanger 色谱图比对与重叠群编辑器&lt;/b&gt;&lt;/p&gt;&lt;p&gt;高性能跨平台应用程序，用于检查 Sanger 色谱图、组装重叠群、绘制限制性酶切图谱和分析序列。&lt;/p&gt;&lt;p&gt;&lt;b&gt;作者：&lt;/b&gt;Pawel Zayakin (&amp;lt;pz@magisters.net&amp;gt;)&lt;/p&gt;&lt;p&gt;&lt;b&gt;GitHub：&lt;/b&gt;&lt;a href=&quot;https://github.com/zajakin/ChromaZ&quot;&gt;https://github.com/zajakin/ChromaZ&lt;/a&gt;&lt;/p&gt;&lt;p&gt;以 MIT 许可证发布。&lt;/p&gt;&lt;hr&gt;&lt;p&gt;基于 &lt;b&gt;Qt %2&lt;/b&gt; 构建（LGPL-3.0，见 帮助 → 关于 Qt）。&lt;/p&gt;&lt;p&gt;限制性内切酶数据：&lt;a href=&quot;http://rebase.neb.com&quot;&gt;REBASE&lt;/a&gt;，一个免费、独立的资源；REBASE 数据不收取任何费用（Roberts R.J. et al., Nucleic Acids Res. 2023, &lt;a href=&quot;https://doi.org/10.1093/nar/gkac975&quot;&gt;doi:10.1093/nar/gkac975&lt;/a&gt;）。&lt;/p&gt;&lt;p&gt;点异质性：采用 PHFinder 的方法（Suárez Menéndez M. et al., PeerJ 2023, &lt;a href=&quot;https://doi.org/10.7717/peerj.16028&quot;&gt;doi:10.7717/peerj.16028&lt;/a&gt;）。&lt;/p&gt;&lt;p&gt;Bowtie 2（GPL-3.0）、minimap2（MIT）和 Primer3（GPL-2.0-or-later）是独立程序，ChromaZ 只负责运行它们；它们不属于 ChromaZ。&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Third-Party Licenses...</source>
        <translation>第三方许可证...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The third-party notices could not be read.</source>
        <translation>无法读取第三方声明。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Third-Party Licenses</source>
        <translation>第三方许可证</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open Sequencing / Alignment Files</source>
        <translation>打开测序 / 比对文件</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)</source>
        <translation>所有支持的文件 (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;文本 (*.txt);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>%1 (unsupported format)</source>
        <translation>%1（不支持的格式）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Files</source>
        <translation>打开文件</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not load:
%1</source>
        <translation>无法加载：
%1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Project</source>
        <translation>打开项目</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:
%1</source>
        <translation>无法加载项目。文件可能无法读取、已损坏或不是 ChromaZ 项目：
%1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open ChromaZ Project</source>
        <translation>打开 ChromaZ 项目</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+24"/>
        <source>ChromaZ Project (*.ChromaZ)</source>
        <translation>ChromaZ 项目 (*.ChromaZ)</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Save Project</source>
        <translation>保存项目</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The project could not be saved to:
%1

%2</source>
        <translation>无法将项目保存到：
%1

%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save ChromaZ Project</source>
        <translation>保存 ChromaZ 项目</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsaved changes</source>
        <translation>未保存的更改</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The workspace has unsaved changes. Save the project before continuing?</source>
        <translation>工作区有未保存的更改。继续之前要保存项目吗？</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Clear list</source>
        <translation>清空列表</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Recent</source>
        <translation>最近打开</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file no longer exists:
%1</source>
        <translation>文件已不存在：
%1</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+40"/>
        <location line="+3"/>
        <source>Restore session</source>
        <translation>恢复会话</translation>
    </message>
    <message>
        <location line="-41"/>
        <source>An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).
Restore it?</source>
        <translation>发现 %1 自动保存的会话（ChromaZ 可能意外关闭了）。
要恢复吗？</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).
Restore them?</source>
        <translation>
            <numerusform>找到 %n 个窗口于 %1 自动保存的会话（ChromaZ 可能意外关闭）。
是否恢复？</numerusform>
        </translation>
    </message>
    <message>
        <location line="+38"/>
        <source>The autosaved session could not be loaded. The file was kept as:
%1</source>
        <translation>无法加载自动保存的会话。文件已另存为：
%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The autosaved session could not be loaded. The file was left in place:
%1</source>
        <translation>无法加载自动保存的会话。文件保留在原处：
%1</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>Move the %n read(s) below the red line into new windows: they are assembled into contigs (Min Id%), one window per contig; reads that join no contig go to one more window</source>
        <translation>
            <numerusform>将红线以下的 %n 条读段移到新窗口：这些读段按 Min Id% 组装为重叠群，每个重叠群一个窗口；未能组入任何重叠群的读段放入另一个窗口</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+35"/>
        <source>All reads are in the contig: nothing to split</source>
        <translation>所有读段都在重叠群中：无需拆分</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Wait until the alignment is finished</source>
        <translation>请等待比对完成</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Assembling contigs from the reads below the line…</source>
        <translation>正在用红线以下的读段组装重叠群…</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+26"/>
        <source>Split into Contigs</source>
        <translation>拆分为重叠群</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Splitting cancelled</source>
        <translation>拆分已取消</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The reads below the line form no contig at Min Id% = %1%</source>
        <translation>在 Min Id% = %1% 时，红线以下的读段无法组成任何重叠群</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Contig %1</source>
        <translation>重叠群 %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unassembled reads</source>
        <translation>未组装的读段</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n read(s) form no contig: moved to a new window</source>
        <translation>
            <numerusform>%n 条读段无法组成重叠群：已移到新窗口</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n new contig window(s)</source>
        <translation>
            <numerusform>%n 个新的重叠群窗口</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>; %n read(s) joined no contig</source>
        <translation>
            <numerusform>；%n 条读段未组入任何重叠群</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Show or hide the annotations (features) of the reference</source>
        <translation>显示或隐藏参考序列的注释</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features</source>
        <translation>参考序列没有注释：请加载 GenBank 参考序列（.gb、.gbk）以查看其注释</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Differences of the consensus from the reference (the arrow exports them as TSV)</source>
        <translation>一致序列与参考序列的差异（箭头可将其导出为 TSV）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to see differences</source>
        <translation>加载参考序列以查看差异</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+264"/>
        <source>No alignment</source>
        <translation>没有比对</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q&lt;20): %7</source>
        <translation>列数：%1   |   已覆盖：%2（%3%）   |   平均深度：%4   |   最大深度：%5   |   深度 ≥ 2：%6%   |   低质量列（Q&lt;20）：%7</translation>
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
        <translation>弱区域测序引物</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>There is no consensus yet: open and align reads first.</source>
        <translation>还没有一致序列：请先打开并比对读段。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Every consensus base is read by at least 2 reads with a mean quality of Q20 or more.</source>
        <translation>一致序列的每个碱基都至少被 2 条读段读到，且平均质量不低于 Q20。</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>%n weak region(s) (%1 bp): press «Design» for sequencing primers</source>
        <translation>
            <numerusform>%n 个弱区域（%1 bp）：按“设计”获取测序引物</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tm Conditions</source>
        <translation>Tm 条件</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties».</source>
        <translation>“性质”中引物库引物和所选区域的最近邻法 Tm（SantaLucia 1998）。</translation>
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
        <translation>引物：</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Find protein...</source>
        <translation>查找蛋白质...</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+16"/>
        <source>Go to</source>
        <translation>转到</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>position in the reference, c1234 or a feature name</source>
        <translation>参考序列中的位置、c1234 或注释名称</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>position in the consensus or c1234 (column)</source>
        <translation>一致序列中的位置或 c1234（列）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Go to:</source>
        <translation>转到：</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+1"/>
        <location line="+4"/>
        <location line="+1"/>
        <source>Export Aligned Reads</source>
        <translation>导出比对后的读段</translation>
    </message>
    <message>
        <location line="-6"/>
        <location line="+11"/>
        <location line="+23"/>
        <source>There are no reads to export.</source>
        <translation>没有可导出的读段。</translation>
    </message>
    <message>
        <location line="-29"/>
        <source>Include the %1 reads excluded from the contig?</source>
        <translation>要包含未纳入重叠群的 %1 条读段吗？</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>The file could not be written:
</source>
        <translation>无法写入文件：
</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Aligned reads written: </source>
        <translation>已写入比对后的读段： </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <location line="+3"/>
        <location line="+5"/>
        <source>Export Reads</source>
        <translation>导出读段</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>As aligned (reverse reads reverse-complemented)</source>
        <translation>按比对结果（反向读段取反向互补）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Original (as read)</source>
        <translation>原始（按读取方向）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orientation of the reads:</source>
        <translation>读段方向：</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reads written: </source>
        <translation>已写入读段： </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3"/>
        <source>Export Consensus FASTQ</source>
        <translation>导出一致序列 FASTQ</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+6"/>
        <source>Export Edited Trace</source>
        <translation>导出编辑后的色谱图</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Export Edited Trace (SCF)</source>
        <translation>导出编辑后的色谱图（SCF）</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The read has no trace data, or the file could not be written:
</source>
        <translation>读段没有色谱图数据，或无法写入文件：
</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Folder for the edited traces of all reads (SCF)</source>
        <translation>保存所有读段编辑后色谱图的文件夹（SCF）</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 of %2 reads written as SCF to %3</source>
        <translation>已将 %1 / %2 条读段以 SCF 格式写入 %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott, error limit %1</source>
        <translation>Mott，错误上限 %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>bases below Phred %1</source>
        <translation>低于 Phred %1 的碱基</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>; reads that would become shorter than %1 bases stay whole</source>
        <translation>；修剪后会短于 %1 个碱基的读段保持完整</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim the low-quality ends of all reads now (%1).
The arrow opens Trim Settings.</source>
        <translation>立即修剪所有读段两端的低质量部分（%1）。
箭头打开修剪设置。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>⚖ Consensus: Majority</source>
        <translation>⚖ 按多数</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>⚖ Consensus: Quality</source>
        <translation>⚖ 按质量</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: each read base is one vote (click to change)</source>
        <translation>一致序列：每个读段碱基算一票（点击切换）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Consensus: read bases vote with their Phred quality (click to change)</source>
        <translation>一致序列：读段碱基按 Phred 质量投票（点击切换）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Analysis Panel</source>
        <translation>分析面板</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>🗺 Coverage</source>
        <translation>🗺 覆盖度</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>🛠 Design...</source>
        <translation>🛠 设计...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check with Primer3</source>
        <translation>🔍 用 Primer3 检查</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tm, GC, self-dimers, hairpin and 3&apos; end stability by Primer3 for the primers selected in this table (all primers when no row is selected); they are ticked in the «Design Primers» window</source>
        <translation>由 Primer3 计算本表中所选引物（未选任何行时为全部引物）的 Tm、GC、自身二聚体、发夹和 3&apos; 端稳定性；它们会在「设计引物」窗口中被勾选</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>🔖 Bookmarks</source>
        <translation>🔖 书签</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>🗂 Analysis Panel</source>
        <translation>🗂 分析面板</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show or hide the analysis panel at the bottom of the window</source>
        <translation>显示或隐藏窗口底部的分析面板</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Command-line options</source>
        <translation>命令行选项</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Find Sequence</source>
        <translation>查找序列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Nucleotide query string:</source>
        <translation>要查找的核苷酸序列：</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>minimap2 -x %1</source>
        <translation>minimap2 -x %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Needs minimap2 2.%1 or later (installed: %2)</source>
        <translation>需要 minimap2 2.%1 或更高版本（已安装：%2）</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Align the reads to the reference with %1 (external program)</source>
        <translation>用 %1（外部程序）将读段比对到参考序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Load a reference sequence to enable %1</source>
        <translation>加载参考序列后才能使用 %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Forget the loaded reference: build the contig from the reads again and re-align</source>
        <translation>忘记已加载的参考序列：重新由读段构建重叠群并重新比对</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No reference is loaded: the contig is built from the reads</source>
        <translation>未加载参考序列：重叠群由读段构建</translation>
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
        <translation>大型读段集</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; contains %2 reads (%3 bases). Loading all of them needs about %4 of memory and makes the alignment slow.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; 包含 %2 条读段（%3 个碱基）。全部加载约需 %4 内存，并会使比对变慢。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reads to load:</source>
        <translation>要加载的读段：</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Load All</source>
        <translation>全部加载</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A random sample (always the same for the same file), in the original order</source>
        <translation>随机抽样（同一文件每次结果相同），保持原始顺序</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The longest reads, in the original order</source>
        <translation>最长的读段，保持原始顺序</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Random %1</source>
        <translation>随机 %1 条</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Longest %1</source>
        <translation>最长 %1 条</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Turn on 🔵 Heteroplasmy to find double peaks</source>
        <translation>打开 🔵 异质性 以查找双峰</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks found with the current settings</source>
        <translation>按当前设置未找到双峰</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Jump to the next double peak (point heteroplasmy)</source>
        <translation>跳到下一个双峰（点异质性）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to the previous double peak (point heteroplasmy)</source>
        <translation>跳到上一个双峰（点异质性）</translation>
    </message>
</context>
<context>
    <name>MiniMapWidget</name>
    <message>
        <location filename="../minimapwidget.cpp" line="+41"/>
        <source>No alignment</source>
        <translation>没有比对</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>max depth %1</source>
        <translation>最大深度 %1</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>n/a</source>
        <translation>无</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Column %1
Depth: %2
Mean Phred: %3</source>
        <translation>第 %1 列
深度：%2
平均 Phred：%3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>
GC (50-bp window): %1 %</source>
        <translation>
GC（50 bp 窗口）：%1 %</translation>
    </message>
</context>
<context>
    <name>Minimap2</name>
    <message>
        <location filename="../minimap2.cpp" line="+84"/>
        <source>lr:hq — accurate long reads (Q20+)</source>
        <translation>lr:hq — 高准确度长读段（Q20+）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sr — short reads</source>
        <translation>sr — 短读段</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>minimap2 was not found.</source>
        <translation>未找到 minimap2。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown minimap2 preset: %1</source>
        <translation>未知的 minimap2 预设：%1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not create a temporary folder for minimap2: %1</source>
        <translation>无法为 minimap2 创建临时文件夹：%1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>minimap2: aligning reads</source>
        <translation>minimap2：正在比对读段</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>minimap2 did not write its result (%1).</source>
        <translation>minimap2 没有写出结果（%1）。</translation>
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
        <translation>参考</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cons</source>
        <translation>一致</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Min length:</source>
        <translation>最小长度：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortest ORF to list and to draw (amino acids, without the stop codon)</source>
        <translation>要列出和绘制的最短 ORF（氨基酸数，不含终止密码子）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Starts:</source>
        <translation> 起始：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ATG + alternative</source>
        <translation>ATG + 替代起始密码子</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop to stop</source>
        <translation>终止到终止</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start codons: ATG; ATG and the alternative starts of the genetic code (toolbar «Code»); or any codon after a stop</source>
        <translation>起始密码子：ATG；ATG 及遗传密码的替代起始密码子（工具栏“密码表”）；或终止密码子之后的任意密码子</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Protein</source>
        <translation>复制蛋白质</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the protein of the selected ORF</source>
        <translation>复制所选 ORF 的蛋白质序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy DNA</source>
        <translation>复制 DNA</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy the DNA of the selected ORF (5&apos;→3&apos; on its strand)</source>
        <translation>复制所选 ORF 的 DNA（在其所在链上 5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Protein Properties...</source>
        <translation>蛋白质性质...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass, composition and hydrophobicity of the selected ORF protein</source>
        <translation>所选 ORF 蛋白质的质量、组成和疏水性</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export Proteins (FASTA)...</source>
        <translation>导出蛋白质（FASTA）...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the proteins of all listed ORFs</source>
        <translation>保存列表中所有 ORF 的蛋白质</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sequence</source>
        <translation>序列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Frame</source>
        <translation>读码框</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start</source>
        <translation>起点</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>End</source>
        <translation>终点</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length (aa)</source>
        <translation>长度 (aa)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Partial</source>
        <translation>不完整</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mass (kDa)</source>
        <translation>质量 (kDa)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No stop codon before the end of the sequence</source>
        <translation>序列结束前没有终止密码子</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Reference</source>
        <translation>参考序列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Contig</source>
        <translation>重叠群</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Consensus</source>
        <translation>一致序列</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>partial</source>
        <translation>不完整</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>  %n ORF(s) on the reference, %1 on the consensus</source>
        <translation>
            <numerusform>  参考序列上 %n 个 ORF，一致序列上 %1 个</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>  %n ORF(s) on the consensus</source>
        <translation>
            <numerusform>  一致序列上 %n 个 ORF</numerusform>
        </translation>
    </message>
    <message>
        <location line="+45"/>
        <location line="+2"/>
        <source>Export ORF Proteins</source>
        <translation>导出 ORF 蛋白质</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
%1</source>
        <translation>无法写入文件：
%1</translation>
    </message>
</context>
<context>
    <name>PhReportDialog</name>
    <message>
        <location filename="../heteroplasmydialogs.cpp" line="+27"/>
        <source>Double peak</source>
        <translation>双峰</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No double peaks</source>
        <translation>没有双峰</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skipped: mean quality %1 &lt; %2</source>
        <translation>已跳过：平均质量 %1 &lt; %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: no chromatogram</source>
        <translation>已跳过：没有色谱图</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: the read does not cover the region</source>
        <translation>已跳过：读段未覆盖该区域</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not aligned yet</source>
        <translation>已跳过：尚未比对</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skipped: not in the contig</source>
        <translation>已跳过：不在重叠群中</translation>
    </message>
    <message>
        <location line="+116"/>
        <source>Point Heteroplasmy Report</source>
        <translation>点异质性报告</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track</source>
        <translation>轨道</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ref pos</source>
        <translation>参考位置</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Column</source>
        <translation>列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Read base</source>
        <translation>读段中位置</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Called</source>
        <translation>识别碱基</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main</source>
        <translation>主峰</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary</source>
        <translation>次峰</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ratio %</source>
        <translation>比例 %</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Main height</source>
        <translation>主峰高度</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Secondary height</source>
        <translation>次峰高度</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mean Q</source>
        <translation>平均 Q</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Double-click a double peak to show it in the alignment</source>
        <translation>双击双峰可在比对中显示它</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>💾 Export TSV...</source>
        <translation>💾 导出 TSV...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n double peak(s)</source>
        <translation>
            <numerusform>%n 个双峰</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source> in %1 of %n analysed read(s)</source>
        <translation>
            <numerusform> 见于 %n 条已分析读段中的 %1 条</numerusform>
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
        <translation>，区域 %1–%2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region from %1</source>
        <translation>，区域从 %1 开始</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>, region up to %1</source>
        <translation>，区域到 %1 为止</translation>
    </message>
    <message>
        <location line="+2"/>
        <source> Highlighting in the alignment is off (🔵 Heteroplasmy).</source>
        <translation> 比对中的高亮已关闭（🔵 异质性）。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+6"/>
        <source>Export Heteroplasmy Report</source>
        <translation>导出异质性报告</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Tab-separated values (*.tsv);;All files (*)</source>
        <translation>制表符分隔值 (*.tsv);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not write %1: %2</source>
        <translation>无法写入 %1：%2</translation>
    </message>
</context>
<context>
    <name>PhSettingsDialog</name>
    <message>
        <location line="-185"/>
        <source>Point Heteroplasmy Settings</source>
        <translation>点异质性设置</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Find and highlight double peaks (point heteroplasmy)</source>
        <translation>查找并高亮双峰（点异质性）</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>MR: a base is reported when its secondary peak is at least this percentage of the main peak.</source>
        <translation>MR：次峰至少达到主峰的这个百分比时报告该碱基。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Main ratio (MR):</source>
        <translation>主峰比（MR）：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off.</source>
        <translation>SR：每侧三个相邻碱基的次峰不得超过 SR × 该次峰，这样真正的双峰才能从背景噪声中凸显出来。100 表示关闭此过滤。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Secondary ratio (SR):</source>
        <translation>次峰比（SR）：</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AQ: reads whose mean Phred quality in the analysed region is lower are skipped (reads without quality values are always analysed). 0 turns this filter off.</source>
        <translation>AQ：在分析区域内平均 Phred 质量较低的读段将被跳过（没有质量值的读段始终参与分析）。0 表示关闭此过滤。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Minimum mean quality (AQ):</source>
        <translation>最低平均质量（AQ）：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>start of each read</source>
        <translation>每条读段的起点</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>First reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>要分析的第一个参考序列位置（从 1 开始，不计空位）；0 — 不限。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region from:</source>
        <translation>区域起点：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>end of each read</source>
        <translation>每条读段的终点</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Last reference position to analyse (1-based, gaps not counted); 0 — no limit.</source>
        <translation>要分析的最后一个参考序列位置（从 1 开始，不计空位）；0 — 不限。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Region to:</source>
        <translation>区域终点：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.</source>
        <translation>方法：PHFinder（Suárez Menéndez et al., PeerJ 2023, %1）。默认值 MR 20 %，SR 0.4，AQ 40。区域只在本次会话中保留。</translation>
    </message>
</context>
<context>
    <name>Primer3</name>
    <message>
        <location filename="../primer3.cpp" line="+302"/>
        <source>Primer3 (primer3_core and its primer3_config folder) was not found.</source>
        <translation>未找到 Primer3（primer3_core 及其 primer3_config 文件夹）。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Primer3 could not be started (%1): %2</source>
        <translation>无法启动 Primer3（%1）：%2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Primer3 did not finish within %1 s.</source>
        <translation>Primer3 未在 %1 秒内完成。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Primer3 stopped unexpectedly</source>
        <translation>Primer3 意外停止</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 failed (exit code %1)</source>
        <translation>Primer3 运行失败（退出代码 %1）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Primer3 returned %1 of %2 results</source>
        <translation>Primer3 返回了 %1 / %2 个结果</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>the primer has no sequence</source>
        <translation>引物没有序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 checks primers of up to %1 nt</source>
        <translation>Primer3 只检查不超过 %1 nt 的引物</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)</source>
        <translation>Primer3 只检查由 A、C、G、T 和 N 组成的引物（不含其他 IUPAC 代码）</translation>
    </message>
</context>
<context>
    <name>PrimerDesignDialog</name>
    <message>
        <location filename="../primerdesigndialog.cpp" line="+51"/>
        <source>Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ&apos;s Tm of the same primer.</source>
        <translation>由 Primer3 计算（SantaLucia 1998，与 ChromaZ 相同），使用“Tm 条件”中的盐浓度和引物浓度；Primer3 还计入会结合 Mg²⁺ 的 0.6 mM dNTP，因此其 Tm 通常比 ChromaZ 中同一引物的 Tm 低 1–2 °C。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; well below the annealing temperature is safe.</source>
        <translation>预测结构的解链温度（Primer3 *_TH 值）：越低越好；远低于退火温度即为安全。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Design Primers (Primer3)</source>
        <translation>设计引物（Primer3）</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The consensus (bases below Q20 are avoided) or the loaded reference, without gaps</source>
        <translation>一致序列（避开低于 Q20 的碱基）或已加载的参考序列，不含空位</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Template:</source>
        <translation>模板：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>PCR primers around the target</source>
        <translation>目标区域两侧的 PCR 引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequencing primers to cover the target</source>
        <translation>覆盖目标区域的测序引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check library primers</source>
        <translation>检查引物库中的引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Task:</source>
        <translation>任务：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>e.g. 120-480; several for sequencing: 1-120, 860-1230</source>
        <translation>例如 120-480；测序可输入多个：1-120, 860-1230</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Positions in the template without gaps, from 1</source>
        <translation>模板中不含空位的位置，从 1 开始</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Selection</source>
        <translation>使用所选区域</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take the target from the selection in the alignment</source>
        <translation>从比对中的所选区域获取目标区域</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Target:</source>
        <translation>目标区域：</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>auto: the target length + 40</source>
        <translation>自动：目标区域长度 + 40</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>auto: the target length + 400</source>
        <translation>自动：目标区域长度 + 400</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>to</source>
        <translation>至</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Product size:</source>
        <translation>产物大小：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pairs to return:</source>
        <translation>返回的引物对数：</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases after a primer are not counted</source>
        <translation>同一条链上引物之间的距离（PRIMER_SEQUENCING_SPACING）；引物之后的前 50 个碱基不计</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Usable read length:</source>
        <translation>可用读长：</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tick All</source>
        <translation>全部勾选</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Untick All</source>
        <translation>全部取消</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+19"/>
        <source>min</source>
        <translation>最小</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+19"/>
        <source>opt</source>
        <translation>最佳</translation>
    </message>
    <message>
        <location line="-18"/>
        <location line="+19"/>
        <source>max</source>
        <translation>最大</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Primer length (nt):</source>
        <translation>引物长度（nt）：</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Primer Tm:</source>
        <translation>引物 Tm：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>🌡 Tm Conditions...</source>
        <translation>🌡 Tm 条件...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Select rows to see the primers as dashed arrows in the «Primer sites» row</source>
        <translation>选择行即可在引物位点行中以虚线箭头显示这些引物</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>🎯 Add to Library</source>
        <translation>🎯 添加到引物库</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the selected primers (all, when no row is selected) to the primer library as «&lt;name&gt;_F1», «&lt;name&gt;_R1», …</source>
        <translation>将所选引物（未选择行时为全部）以“&lt;名称&gt;_F1”“&lt;名称&gt;_R1”…的名字添加到引物库</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>📋 Copy Table</source>
        <translation>📋 复制表格</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Select a region in the alignment first.</source>
        <translation>请先在比对中选择一个区域。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Consensus (%1 bp)</source>
        <translation>一致序列（%1 bp）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reference (%1 bp)</source>
        <translation>参考序列（%1 bp）</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>🔍 Check</source>
        <translation>🔍 检查</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>🛠 Design</source>
        <translation>🛠 设计</translation>
    </message>
    <message numerus="yes">
        <location line="+394"/>
        <source>%n of %1 primer(s) ticked: press «Check Ticked».</source>
        <translation>
            <numerusform>已勾选 %n / %1 条引物：请点击「检查已勾选」。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>位点：在参考序列上，+ 为正链、− 为反链，位置从 1 开始（最多 2 个错配，最后 8 个碱基须完全匹配）。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).</source>
        <translation>位点：在共有序列上，+ 为正链、− 为反链，位置从 1 开始（最多 2 个错配，最后 8 个碱基须完全匹配）。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No template: binding sites are not searched.</source>
        <translation>没有模板：不搜索结合位点。</translation>
    </message>
    <message>
        <location line="-330"/>
        <source>Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures are calculated by Primer3.</source>
        <translation>Na⁺ %1 mM，Mg²⁺ %2 mM，引物 %3 nM — 来自“Tm 条件”；Tm 和二级结构由 Primer3 计算。</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Cannot read the target «%1»: use ranges like 120-480.</source>
        <translation>无法识别目标区域“%1”：请使用 120-480 这样的范围。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The target %1-%2 is outside the template (1-%3).</source>
        <translation>目标区域 %1-%2 超出模板范围（1-%3）。</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>There is no template: align reads or load a reference first.</source>
        <translation>没有模板：请先比对读段或加载参考序列。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter a target (for example 120-480) or use the selection.</source>
        <translation>请输入目标区域（例如 120-480）或使用所选区域。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>PCR primers are designed around one target: enter a single range.</source>
        <translation>PCR 引物围绕一个目标区域设计：请只输入一个范围。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Design Primers</source>
        <translation>设计引物</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Primer3 was not found.</source>
        <translation>未找到 Primer3。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in Alignment → External Tools, or choose its folder there.</source>
        <translation>Primer3（GPL-2.0-or-later）是独立程序，ChromaZ 可以运行它，但不包含它。Linux：sudo apt install primer3；macOS：brew install primer3；Windows：在“比对 → 外部程序”中下载，或在那里选择其文件夹。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>External Tools...</source>
        <translation>外部程序...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Running Primer3…</source>
        <translation>正在运行 Primer3…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>The template has changed: run the design again.</source>
        <translation>模板已改变：请重新运行设计。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Left primer (5&apos;→3&apos;)</source>
        <translation>左引物（5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Right primer (5&apos;→3&apos;)</source>
        <translation>右引物（5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tm L / R (°C)</source>
        <translation>Tm 左 / 右（°C）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>GC L / R (%)</source>
        <translation>GC 左 / 右（%）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Product (bp)</source>
        <translation>产物（bp）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dimers L / R / pair (°C)</source>
        <translation>二聚体 左 / 右 / 引物对（°C）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Hairpins L / R (°C)</source>
        <translation>发夹 左 / 右（°C）</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+30"/>
        <source>Penalty</source>
        <translation>罚分</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C
Self-dimers L any %5 / 3&apos; %6, R any %7 / 3&apos; %8; pair any %9 / 3&apos; %10 °C
3&apos; end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14</source>
        <translation>左 %1 (+)，右 %2 (−)；产物 %3 bp，产物 Tm %4 °C
自身二聚体 左 任意 %5 / 3&apos; %6，右 任意 %7 / 3&apos; %8；引物对 任意 %9 / 3&apos; %10 °C
3&apos; 端 ΔG 左 %11，右 %12 kcal/mol；罚分 左 %13，右 %14</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Primer3 found no primer pairs.</source>
        <translation>Primer3 没有找到引物对。</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n primer pair(s) (best first).</source>
        <translation>
            <numerusform>%n 对引物（最佳的在前）。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Primer (5&apos;→3&apos;)</source>
        <translation>引物（5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Strand</source>
        <translation>链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Position</source>
        <translation>位置</translation>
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
        <translation>二聚体 任意 / 3&apos;（°C）</translation>
    </message>
    <message>
        <location line="-31"/>
        <location line="+31"/>
        <source>Hairpin (°C)</source>
        <translation>发夹（°C）</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Reads %1 from %2; 3&apos; end ΔG %3 kcal/mol</source>
        <translation>从 %2 开始%1读取；3&apos; 端 ΔG %3 kcal/mol</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>leftwards (reverse strand)</source>
        <translation>向左（反向链）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>rightwards (forward strand)</source>
        <translation>向右（正向链）</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Primer3 found no sequencing primers.</source>
        <translation>Primer3 没有找到测序引物。</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n sequencing primer(s) (forward reads rightwards, reverse leftwards).</source>
        <translation>
            <numerusform>%n 个测序引物（正向引物向右读，反向引物向左读）。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Primer</source>
        <translation>引物</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>序列（5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (strand, position)</source>
        <translation>位点（链、位置）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>3&apos; end ΔG (kcal/mol)</source>
        <translation>3&apos; 端 ΔG（kcal/mol）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Notes</source>
        <translation>备注</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>not checked (Primer3 stopped earlier)</source>
        <translation>未检查（Primer3 提前停止）</translation>
    </message>
    <message numerus="yes">
        <location line="-236"/>
        <source>Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3&apos; end stability); %n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.</source>
        <translation>
            <numerusform>勾选要用 Primer3 检查的库引物（Tm、GC、自身二聚体、发夹、3&apos; 端稳定性）；已勾选 %n 条。模板上的结合位点会立即显示；选中行即可在比对中查看。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>🔍 Check Ticked</source>
        <translation>🔍 检查已勾选</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter the target and press «Design» for PCR primer pairs.</source>
        <translation>输入目标区域并点击「设计」以获得 PCR 引物对。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter the target(s) and press «Design» for sequencing primers.</source>
        <translation>输入一个或多个目标区域并点击「设计」以获得测序引物。</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Tick the primers to check in the first column.</source>
        <translation>请在第一列勾选要检查的引物。</translation>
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
        <translation>没有结果</translation>
    </message>
    <message numerus="yes">
        <location line="+126"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1（%2），%n 个错配</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>反链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>正链</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No binding site on the template (up to 2 mismatches, the last 8 bases exact)</source>
        <translation>模板上没有结合位点（最多 2 个错配，最后 8 个碱基须完全匹配）</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%n primer(s) checked</source>
        <translation>
            <numerusform>已检查 %n 个引物</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>, %n not checked (see Notes)</source>
        <translation>
            <numerusform>，%n 个未检查（见备注）</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Warning: %1</source>
        <translation>警告：%1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tick to check this primer with Primer3</source>
        <translation>勾选以用 Primer3 检查此引物</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>reference</source>
        <translation>参考序列</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>consensus</source>
        <translation>一致序列</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Primer3 %1, %2 %3 (%4), Tm %5 °C</source>
        <translation>Primer3 %1, %2 %3 (%4), Tm %5 °C</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>PCR pair %1, product %2 bp</source>
        <translation>PCR 引物对 %1，产物 %2 bp</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>sequencing primer</source>
        <translation>测序引物</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n primer(s) added to the library (%1).</source>
        <translation>
            <numerusform>已向引物库添加 %n 个引物（%1）。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These primers are already in the library.</source>
        <translation>这些引物已在引物库中。</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n row(s) copied as tab-separated text.</source>
        <translation>
            <numerusform>已将 %n 行复制为制表符分隔的文本。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrimersTab</name>
    <message>
        <location filename="../primerstab.cpp" line="+55"/>
        <source>Add...</source>
        <translation>添加...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add a primer by name and sequence</source>
        <translation>按名称和序列添加引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste</source>
        <translation>粘贴</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from the clipboard: lines «name&lt;TAB&gt;sequence» or FASTA</source>
        <translation>从剪贴板添加引物：“名称&lt;TAB&gt;序列”格式的行或 FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Import FASTA...</source>
        <translation>导入 FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add primers from a FASTA file</source>
        <translation>从 FASTA 文件添加引物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export FASTA...</source>
        <translation>导出 FASTA...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the selected primers (or all) as FASTA</source>
        <translation>将所选引物（或全部）保存为 FASTA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>删除</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Remove the selected own primers (built-in primers can only be hidden)</source>
        <translation>删除所选的自定义引物（内置引物只能隐藏）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Show</source>
        <translation>显示</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sequence (5&apos;→3&apos;)</source>
        <translation>序列（5&apos;→3&apos;）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Length</source>
        <translation>长度</translation>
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
        <translation>位点（参考）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Sites (Cons)</source>
        <translation>位点（一致）</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Note</source>
        <translation>备注</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the binding sites in the «Primer sites» row and use the primer for vector trimming (the Primer3 check uses the selected rows instead)</source>
        <translation>在「引物」行显示结合位点，并用该引物修剪载体序列（Primer3 检查使用所选的行）</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Binding sites: + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact); double-click a row to show its first site</source>
        <translation>结合位点：+ 为正链、− 为反链，位置从 1 开始（最多 2 个错配，最后 8 个碱基须完全匹配）；双击某行可显示其第一个位点</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)</source>
        <translation>按“Tm 条件”计算的最近邻法 Tm（🎯 引物 菜单）</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Built-in primer (Addgene sequencing primers list): can be hidden, not removed</source>
        <translation>内置引物（Addgene 测序引物列表）：可以隐藏，不能删除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Added for this session (--primers): not saved</source>
        <translation>仅为本次会话添加（--primers）：不会保存</translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>%1 (%2 strand), %n mismatch(es)</source>
        <translation>
            <numerusform>%1（%2），%n 个错配</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reverse</source>
        <translation>反链</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>forward</source>
        <translation>正链</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>built-in</source>
        <translation>内置</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>built-in: %1</source>
        <translation>内置：%1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>this session: %1</source>
        <translation>本次会话：%1</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n primer(s), %1 shown</source>
        <translation>
            <numerusform>%n 个引物，显示 %1 个</numerusform>
        </translation>
    </message>
    <message>
        <location line="+43"/>
        <location line="+14"/>
        <location line="+10"/>
        <source>Add Primer</source>
        <translation>添加引物</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>5&apos;→3&apos;, IUPAC codes allowed</source>
        <translation>5&apos;→3&apos;，允许使用 IUPAC 代码</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>名称：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sequence:</source>
        <translation>序列：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>备注：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N).</source>
        <translation>请输入名称和由 IUPAC 核苷酸代码（A C G T R Y S W K M B D H V N）组成的序列。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This primer is already in the library.</source>
        <translation>该引物已在引物库中。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste Primers</source>
        <translation>粘贴引物</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The clipboard has no primers: expected lines «name&lt;TAB&gt;sequence» or FASTA.</source>
        <translation>剪贴板中没有引物：需要“名称&lt;TAB&gt;序列”格式的行或 FASTA。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> · %1 pasted</source>
        <translation> · 已粘贴 %1 个</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+2"/>
        <source>Import Primers</source>
        <translation>导入引物</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)</source>
        <translation>FASTA (*.fasta *.fa *.fas *.txt);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file could not be read:
</source>
        <translation>无法读取文件：
</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No primers were found in the file.</source>
        <translation>文件中未找到引物。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 of %2 primers added (the others are already in the library).</source>
        <translation>已添加 %1 / %2 个引物（其余已在引物库中）。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+4"/>
        <source>Export Primers</source>
        <translation>导出引物</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The file could not be written:
</source>
        <translation>无法写入文件：
</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Remove Primers</source>
        <translation>删除引物</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Built-in primers cannot be removed; untick «Show» to hide them.</source>
        <translation>内置引物不能删除；取消勾选“显示”即可隐藏它们。</translation>
    </message>
</context>
<context>
    <name>SnapGene</name>
    <message>
        <location filename="../snapgene.cpp" line="+128"/>
        <source>The file could not be opened.</source>
        <translation>无法打开文件。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file is larger than 50 MB.</source>
        <translation>文件大于 50 MB。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The file is damaged (a truncated packet header).</source>
        <translation>文件已损坏（数据包头不完整）。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The file is damaged (a packet is longer than the rest of the file).</source>
        <translation>文件已损坏（数据包长于文件剩余部分）。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+23"/>
        <source>This is not a SnapGene .dna file.</source>
        <translation>这不是 SnapGene .dna 文件。</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>The DNA packet is empty.</source>
        <translation>DNA 数据包为空。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>The file has no DNA sequence.</source>
        <translation>文件中没有 DNA 序列。</translation>
    </message>
</context>
<context>
    <name>ToolIO</name>
    <message>
        <location filename="../samalign.cpp" line="+175"/>
        <source>Could not write %1: %2</source>
        <translation>无法写入 %1：%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 could not be started (%2): %3</source>
        <translation>无法启动 %1（%2）：%3</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 stopped unexpectedly%2</source>
        <translation>%1 意外停止%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 failed (exit code %2)%3</source>
        <translation>%1 运行失败（退出代码 %2）%3</translation>
    </message>
</context>
<context>
    <name>TreeTab</name>
    <message>
        <location filename="../treetab.cpp" line="+168"/>
        <source>Neighbor-Joining</source>
        <translation>邻接法</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Neighbor-Joining: unrooted tree, rooted at the reference or at the midpoint; UPGMA: rooted tree that assumes a constant rate</source>
        <translation>邻接法：无根树，以参考序列或最长路径的中点为根；UPGMA：假定速率恒定的有根树</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Jukes–Cantor</source>
        <translation>Jukes–Cantor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>p-distance</source>
        <translation>p 距离</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Distance: share of differing bases (p-distance) or its Jukes–Cantor correction for multiple substitutions. Only columns where both sequences have A, C, G or T are compared</source>
        <translation>距离：不同碱基所占比例（p 距离）或其针对多重替换的 Jukes–Cantor 校正。只比较两条序列均为 A、C、G 或 T 的列</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> Min overlap:</source>
        <translation> 最小重叠：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source> bp</source>
        <translation> bp</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree</source>
        <translation>一对序列至少需要比较的列数；重叠较少的序列不纳入系统树</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reference</source>
        <translation>参考序列</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reference to the tree and root the Neighbor-Joining tree at it</source>
        <translation>将参考序列加入系统树，并以其为邻接树的根</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reads below the line</source>
        <translation>线下读段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add the reads below the red line (not in the contig), in red</source>
        <translation>以红色加入红线以下（未进入重叠群）的读段</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>📤 Export</source>
        <translation>📤 导出</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Newick</source>
        <translation>复制 Newick</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Newick...</source>
        <translation>保存 Newick...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Image (PNG, PDF)...</source>
        <translation>保存图片（PNG、PDF）...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Distance Matrix</source>
        <translation>复制距离矩阵</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Too many sequences for a tree: %1 (at most %2)</source>
        <translation>序列过多，无法建树：%1（最多 %2）</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>A tree needs at least 2 sequences that overlap by %n column(s) or more</source>
        <translation>
            <numerusform>建树至少需要 2 条重叠不少于 %n 列的序列</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n sequence(s)</source>
        <translation>
            <numerusform>%n 条序列</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rooted at the reference</source>
        <translation>以参考序列为根</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>midpoint root</source>
        <translation>中点为根</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>scale: substitutions per site</source>
        <translation>标尺：每位点替换数</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>scale: differences per site</source>
        <translation>标尺：每位点差异数</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>not in the tree (overlap &lt; %1 bp): %2</source>
        <translation>未纳入系统树（重叠 &lt; %1 bp）：%2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Save Tree (Newick)</source>
        <translation>保存系统树（Newick）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Newick (*.nwk *.newick *.tree);;All Files (*)</source>
        <translation>Newick (*.nwk *.newick *.tree);;所有文件 (*)</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+49"/>
        <source>Save Tree</source>
        <translation>保存系统树</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+49"/>
        <source>Could not write %1</source>
        <translation>无法写入 %1</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Save Tree Image</source>
        <translation>保存系统树图片</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png);;PDF (*.pdf)</source>
        <translation>PNG 图片 (*.png);;PDF (*.pdf)</translation>
    </message>
</context>
<context>
    <name>TreeView</name>
    <message>
        <location line="-203"/>
        <source>Click to show the sequence in the alignment</source>
        <translation>点击以在比对中显示该序列</translation>
    </message>
</context>
<context>
    <name>TrimSettingsDialog</name>
    <message>
        <location filename="../trimsettingsdialog.cpp" line="+12"/>
        <source>Trim Settings</source>
        <translation>修剪设置</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings.</source>
        <translation>“✂ 按质量修剪”会用这些设置一次修剪所有读段两端的低质量部分。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mott (error limit)</source>
        <translation>Mott（错误上限）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Phred threshold</source>
        <translation>Phred 阈值</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);
Phred threshold cuts bases below the threshold from both ends</source>
        <translation>Mott 保留读段中质量平衡最好的一段（改进的 Mott 算法）；
Phred 阈值从两端切除低于阈值的碱基</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Method:</source>
        <translation>方法：</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)</source>
        <translation>错误概率高于此上限的碱基会降低保留片段的得分（0.05 ≈ Phred 13）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error limit:</source>
        <translation>错误上限：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Minimum Phred:</source>
        <translation>最低 Phred：</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> bases</source>
        <translation> 个碱基</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>no limit</source>
        <translation>不限</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reads that would become shorter are not trimmed; they are listed in the status bar</source>
        <translation>修剪后会变短的读段不修剪；它们会列在状态栏中</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep reads whole if shorter than:</source>
        <translation>短于此长度的读段保持完整：</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim reads when loading</source>
        <translation>加载时修剪读段</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New reads are trimmed with these settings before they are aligned (one Undo step with the loading)</source>
        <translation>新读段在比对前用这些设置修剪（与加载合为一个撤销步骤）</translation>
    </message>
</context>
<context>
    <name>VirtualGelDialog</name>
    <message>
        <location filename="../virtualgel.cpp" line="+39"/>
        <source>Virtual Gel — restriction digest</source>
        <translation>虚拟凝胶 — 限制性酶切</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;Select enzymes (up to %3):</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 bp&lt;br&gt;选择酶（最多 %3 种）：</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter enzymes…</source>
        <translation>筛选酶…</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>%1  (%n cut(s))</source>
        <translation>
            <numerusform>%1  （%n 个切点）</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Circular molecule (plasmid)</source>
        <translation>环状分子（质粒）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add undigested lane</source>
        <translation>添加未酶切泳道</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Save gel as PNG…</source>
        <translation>将凝胶保存为 PNG…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save gel image</source>
        <translation>保存凝胶图像</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Virtual Gel</source>
        <translation>虚拟凝胶</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not save:
%1</source>
        <translation>无法保存：
%1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Uncut</source>
        <translation>未酶切</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uncut: %1 bp
</source>
        <translation>未酶切：%1 bp
</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%1 (%n cut(s) at %2): %3 bp
</source>
        <translation>
            <numerusform>%1（%n 个切点，位于 %2）：%3 bp
</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Only the first %1 selected enzymes are shown.</source>
        <translation>只显示所选的前 %1 种酶。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select one or more enzymes in the list.</source>
        <translation>请在列表中选择一种或多种酶。</translation>
    </message>
</context>
</TS>
