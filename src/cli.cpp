#include "cli.h"
#include <QCoreApplication>
#include <QRegularExpression>

namespace Cli {

void setupParser(QCommandLineParser &p) {
  p.setApplicationDescription(
      "ChromaZ — contig alignment viewer and Sanger chromatogram editor.\n"
      "Files and options given on the command line are applied right after start-up.");
  p.setOptionsAfterPositionalArgumentsMode(QCommandLineParser::ParseAsOptions);
  p.addHelpOption();
  p.addVersionOption();

  p.addPositionalArgument("files",
      "Sequencing files to open: .ab1 .scf .fasta .fa .gb .gbk .fastq .fq .txt, "
      "or a .ChromaZ project (a project replaces the current workspace).", "[files...]");

  p.addOptions({
    {{"p", "project"}, "Open a .ChromaZ project.", "file"},
    {{"r", "reference"}, "Use the first record of a FASTA/GenBank file, or a SnapGene .dna file, as the reference (default: longest read).", "file"},
    {{"a", "algorithm"},
        "Alignment algorithm: overlap (CAP3-style, default; also cap3), gotoh, nw, sw, seed (seed & extend, "
        "BLAST-like; also blast), banded, wfa, clustal (progressive MSA), bowtie2 or minimap2 (external programs; "
        "need --reference or a project with a reference), or 0-9.", "name"},
    {"bowtie2-dir", "Folder with bowtie2-align-s and bowtie2-build-s (default: the usual places and PATH).", "dir"},
    {"minimap2-dir", "Folder with minimap2 (default: the usual places and PATH).", "dir"},
    {"minimap2-preset", "minimap2 preset: map-ont (default; Sanger and Nanopore reads), lr:hq, map-hifi, sr.", "name"},
    {"primers", "Add the primers of this FASTA file (or «name<TAB>sequence» lines) to the library for this session.", "file"},
    {"max-reads", "Load at most this many reads from one FASTA/FASTQ file, as a random sample (0 = all, default 2000).", "n"},
    {{"i", "min-identity"}, "Minimum identity (%) for a read to join the contig (default 45).", "percent"},
    {{"t", "table"}, "Genetic code: standard (default), mito, bacterial, or 0-2.", "name"},
    {"no-auto-rc", "Disable automatic reverse-complement detection."},
    {"iupac", "Use IUPAC ambiguity codes in the consensus."},
    {"consensus", "Consensus: quality (default; read bases vote with their Phred quality) or majority (one vote per base).", "mode"},
    {"refine", "Consensus refinement rounds: re-align reads to the built consensus (0-10, default 0).", "n"},
    {"threads", "Alignment worker threads (0 = automatic).", "n"},
    {"no-orf-a", "Hide the 6-frame translation of the reference (ORF A)."},
    {"no-orf-b", "Hide the 6-frame translation of the consensus (ORF B)."},
    {"restriction", "Show restriction sites."},
    {"heteroplasmy", "Find point heteroplasmy (double peaks, PHFinder method) and mark it in cyan."},
    {"ph-main-ratio", "Heteroplasmy: minimum secondary-to-main peak ratio, % (MR, default 20).", "percent"},
    {"ph-secondary-ratio",
        "Heteroplasmy: secondary peaks of the 3 neighbours on each side must not exceed this ratio "
        "of the candidate's secondary peak (SR, default 0.4; 100 = off).", "ratio"},
    {"ph-min-quality", "Heteroplasmy: skip reads whose mean Phred quality in the region is lower (AQ, default 40).", "phred"},
    {"ph-region", "Heteroplasmy: analyse only these reference positions (1-based, e.g. 16024-16569).", "start-end"},
    {"trim-mott", "Trim low-quality read ends after alignment with the modified Mott algorithm at this error limit (0.001-0.5, e.g. 0.05).", "limit"},
    {"trim-quality", "Trim low-quality read ends below this Phred score after alignment.", "phred"},
    {"trim-vectors", "Trim the vector primers shown in the primer library (M13, T7, SP6…) from read ends after alignment."},
    {"export-fasta", "Write the consensus as FASTA.", "file"},
    {"export-gbk", "Write the consensus as annotated GenBank.", "file"},
    {"export-png", "Save the alignment view as PNG.", "file"},
    {"export-view-pdf", "Save the alignment view (or --view-columns) as a vector PDF.", "file"},
    {"view-columns", "Columns of the alignment for --export-view-pdf (1-based, e.g. 100-250; default: all).", "start-end"},
    {"export-pdf", "Write a PDF alignment report.", "file"},
    {"pdf-bases", "Bases per line in the PDF report (default 60).", "n"},
    {"export-aligned", "Write the reference, the consensus and the contig reads as gapped FASTA in alignment columns.", "file"},
    {"export-reads", "Write the current reads (after trimming and edits) as FASTA, or FASTQ for .fastq/.fq, as aligned.", "file"},
    {"export-consensus-fastq", "Write the consensus with its quality (quality-weighted consensus) as FASTQ.", "file"},
    {"export-diff", "Write the differences of the consensus from the reference as TSV (needs --reference).", "file"},
    {"export-tree", "Write the Neighbor-Joining tree of the contig reads (Jukes-Cantor distances, overlap of 50 columns or more; the reference, if loaded, as the root) in Newick format.", "file"},
    {"export-ph", "Write the heteroplasmy report as TSV (with the current thresholds, also without --heteroplasmy).", "file"},
    {"save-project", "Save the resulting workspace as a .ChromaZ project.", "file"},
    {"quit", "Exit after performing the requested exports (batch mode)."},
  });
}

QString helpText() {
  QCommandLineParser p;
  setupParser(p);
  QString t = p.helpText();
  t += "\nExamples:\n"
       "  ChromaZ read1.ab1 read2.ab1 --algorithm clustal --refine 2\n"
       "  ChromaZ -p sample.ChromaZ --export-fasta consensus.fasta --quit\n"
       "  ChromaZ reads/*.ab1 -r plasmid.gb --trim-quality 20 --trim-vectors --export-pdf report.pdf --quit\n"
       "  ChromaZ reads/*.ab1 -r plasmid.fasta -a bowtie2 --export-fasta consensus.fasta --quit\n"
       "  ChromaZ nanopore.fastq -r plasmid.fasta -a minimap2 --max-reads 300 --export-fasta consensus.fasta --quit\n"
       "  ChromaZ mito/*.ab1 -r rCRS.fasta --heteroplasmy --ph-region 16024-16569 --export-ph ph.tsv --quit\n"
       "\nIn batch mode (--quit) run with QT_QPA_PLATFORM=offscreen on a machine without a display.\n";
  return t;
}

int parseAlgorithm(const QString &text) {
  const QString t = text.trimmed().toLower();
  static const char *names[] = {"cap3", "gotoh", "nw", "sw", "blast", "banded", "wfa", "clustal", "bowtie2", "minimap2"};
  for (int i = 0; i < 10; ++i) if (t == names[i]) return i;
  if (t == "overlap") return 0;   // новые имена (L11); cap3 и blast остаются синонимами
  if (t == "seed") return 4;
  if (t == "bt2") return 8;
  if (t == "mm2") return 9;
  bool ok = false;
  int v = t.toInt(&ok);
  return (ok && v >= 0 && v <= 9) ? v : -1;
}

int parseTable(const QString &text) {
  const QString t = text.trimmed().toLower();
  if (t == "standard") return 0;
  if (t == "mito" || t == "mitochondrial") return 1;
  if (t == "bacterial" || t == "plastid") return 2;
  bool ok = false;
  int v = t.toInt(&ok);
  return (ok && v >= 0 && v <= 2) ? v : -1;
}

int parseConsensusMode(const QString &text) {
  const QString t = text.trimmed().toLower();
  if (t == "majority") return 0;
  if (t == "quality" || t == "quality-weighted") return 1;
  return -1;
}

bool parseRegion(const QString &text, int &start, int &end) {
  static const QRegularExpression re(QStringLiteral("^\\s*(\\d{1,9})\\s*(?:-|–|:|\\.\\.)\\s*(\\d{1,9})\\s*$"));
  const QRegularExpressionMatch m = re.match(text);
  if (!m.hasMatch()) return false;
  const int s = m.captured(1).toInt(), e = m.captured(2).toInt();
  if (s < 1 || e < s) return false;
  start = s;
  end = e;
  return true;
}

} // namespace Cli
