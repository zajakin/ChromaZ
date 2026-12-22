# Changelog

All notable changes to ChromaZ, newest first. Every version is the tag `vX.Y.Z` of this repository; the downloads are on the [Releases](https://github.com/zajakin/ChromaZ/releases) page, and the program is described in the [README](README.md).

## [Unreleased]

## [1.2.1] — 2026-12-22

A bug-fix release.

### Fixed
- *External Tools → ⬇ Download…* downloaded nothing: the progress window flashed and closed, because closing it counted as *Cancel*, so neither the confirmation nor the download followed. Now Bowtie 2, minimap2 and Primer3 are downloaded, checked and installed as plugins on Windows, macOS and Linux x86_64. The same flaw in 1.1.0 hid the result of the Bowtie 2 download on Windows.
- In batch mode, the message about a missing Bowtie 2 or minimap2 suggested `sudo apt install` also on Windows and macOS; it now names *External Tools → Download* (and Homebrew on macOS).

## [1.2.0] — 2026-12-22

### Added
- **Plugins for the external programs**: *External Tools → ⬇ Download…* now works on Windows, macOS and Linux x86_64 for Bowtie 2, minimap2 and Primer3. The packages come from the separate project [ChromaZ-plugins](https://github.com/zajakin/ChromaZ-plugins), which builds the programs from the unmodified sources and publishes the sources with them; ChromaZ checks the SHA-256 from its list and unpacks the plugin into its data folder (`Data` in the portable version).
- **🧩 Split into Contigs** (next to *Min Id%* and in the *Alignment* menu), in the spirit of Vector NTI ContigExpress: the reads below the red line are assembled into contigs of their own, each opened in a new window; the reads that join no contig go to one more window. The reads keep their edits, and the first window can undo the split.
- **🌳 Tree** tab of the analysis panel (toolbar button, *Analysis* menu): a phylogenetic tree of the contig reads by Neighbor-Joining or UPGMA on Jukes–Cantor or p-distances, optionally with the reference (as the root) and the reads below the red line; a click on a name shows the read; Newick, PNG, PDF and the distance matrix. Command line: `--export-tree`.
- **🔤 Bases Only** (*Results & Annotations* toolbar and the *View* menu): hides the chromatograms and leaves the base letters with their quality, so the differences between reads are easier to see; pressed again, it shows the traces.
- **Select whole sequence** (Ctrl+A, *Edit* menu and the right-click menu): the read, consensus or reference with the selection; without a selection, the consensus.

### Changed
- Selecting a sequence: dragging past the window edge scrolls the view and keeps selecting; Shift + click and Shift + ←/→ extend the selection (Ctrl + Shift — 10 bases), and the view follows the cursor.
- Primer check: *Design Primers → Check library primers* lists the whole library at once with the binding sites on the template; the primers to check are ticked in the window itself (*🔍 Check with Primer3* on the Primers tab ticks the rows selected there), and the «Show» tick no longer decides what is checked. The binding sites in the window and in the Sites columns of the Primers tab show their strand and positions (`+120–139`, `−436–455`); a double-click on the tab shows the first site. Switching the task clears the old results, and errors are shown in red.
- Several ChromaZ windows can be open at once; every window autosaves to its own file, and all of them are offered for restore after a crash.

## [1.1.0] — 2026-12-02

### Added
- **Point heteroplasmy** (double peaks) by the PHFinder method: the 🔵 Heteroplasmy button, cyan marks in the header, the reads and the mini-map, ◀ PH / PH ▶ navigation, settings (main and secondary ratio, minimum quality, reference region) and a report with TSV export. Command line: `--heteroplasmy`, `--ph-main-ratio`, `--ph-secondary-ratio`, `--ph-min-quality`, `--ph-region`, `--export-ph`.
- **Bowtie 2 and minimap2** as alignment algorithms for a loaded reference. They are separate programs and are not included in the packages: *Alignment → External Tools…* shows whether they are found, and on Windows **Download…** fetches them after confirmation, with a SHA-256 check. minimap2 presets `map-ont`, `lr:hq`, `map-hifi` and `sr`; the ends of long reads that stick out of the reference are clipped. Command line: `-a bowtie2`, `-a minimap2`, `--bowtie2-dir`, `--minimap2-dir`, `--minimap2-preset`.
- **Large FASTA/FASTQ read sets**: load all reads, a random sample or the longest N (`--max-reads` in batch mode).
- **Quality-weighted consensus** with a quality for every consensus column, now the default; the majority consensus is still available (`--consensus`).
- **Trimming in one click**: ✂ Trim Low Quality (modified Mott algorithm or a Phred threshold, minimum remaining length, optionally on loading) and ✂ Trim Vector Primers, which removes the primers of the library. Command line: `--trim-mott`, `--trim-quality`, `--trim-vectors`.
- **Analysis Panel** at the bottom of the window with the Coverage, Differences, Primers, ORFs and Bookmarks tabs; a GC band on the mini-map; the header rows are chosen in *View → Header Rows*.
- **Reference annotations** from GenBank FEATURES and SnapGene `.dna` files in up to three lanes, with tooltips; a feature can be selected, copied or translated. Circular molecules are digested as circles in the virtual gel, and the GenBank export carries the features covered by the consensus.
- **SnapGene `.dna` files** as a reference (also with `-r`); their primers join the primer library.
- **Differences from the reference**: substitutions, MNVs, insertions, deletions, ambiguous and uncovered positions, with the effect in CDS features and the support on both strands; TSV export, `--export-diff`.
- **Primer library** with 23 built-in sequencing primers and your own (FASTA import and export, `--primers`); binding sites on both strands with mismatches and the nearest-neighbour Tm in the Primer sites row.
- **Primer design with Primer3**, a separate program: PCR primers around a target, sequencing primers that cover a target, checks of library primers and sequencing primers for weakly read regions. Results are drawn as arrows and can be added to the library.
- **ORF list** with a minimum length and start rules; copy and export of proteins.
- **Search** with IUPAC codes, up to 3 mismatches, on both strands and in the six-frame translation; **Go to** a position, a column or a feature (Ctrl+G); **bookmarks with notes** (Ctrl+B, F2), saved in projects.
- **Enzyme selection** with site counts, quick picks (unique, two and non-cutters, site ≥ 6 bp) and named enzyme sets.
- **Exports**: aligned reads (gapped FASTA), reads as FASTA or FASTQ, the consensus as FASTQ with its quality, edited traces as SCF v3, the selection as a vector PDF or a 300-dpi PNG. Command line: `--export-aligned`, `--export-reads`, `--export-consensus-fastq`, `--export-view-pdf`, `--view-columns`.
- **Lab calculators**: amount and copies, ligation, assembly, absorbance, dilution and molarity, OD600. The Properties window shows the amount (molecular weight, ε260, ng ↔ pmol ↔ copies) and more protein properties (pI, charge, ε280).
- **Results & Annotations toolbar**; all toolbars fit in six rows at 1280×800.
- **Interface in Russian, German, Spanish, Portuguese (Brazil), Latvian, Chinese (Simplified) and Hindi** (Qt Linguist): ChromaZ follows the language of the system, or the language chosen in *View → 🌐 Language* and with the 🌐 button on the *File & Project* toolbar (used after a restart). The standard Qt dialogs are translated too; batch mode, the command-line help and exported files stay in English. New translations are added as `src/translations/chromaz_<language>.ts` (see the README).
- **Portable packages** for Windows (ZIP), Linux (tar.gz with Qt included; x86_64, Ubuntu 22.04, Debian 12 or newer) and macOS (ZIP): settings, the autosaved session and downloaded programs stay in the `Data` folder next to ChromaZ. Chocolatey package **`chromaz.portable`**.
- **`SHA256SUMS.txt`** in every release.
- **Licence information**: the `licenses/` folder and `NOTICE.md` in the packages, *Help → About ChromaZ* with *Third-Party Licenses…* and *About Qt*, and the `copyright` file in the `.deb` package.

### Changed
- The auto-contig seed is the longest of the reads that overlap the most other reads, not simply the longest read. With reads of several clones, the forward reads now align on their common vector region instead of aligning as noise to a reverse read of another clone. For reads of one template the seed is the same as before.
- The default consensus is quality-weighted instead of a majority vote, so the consensus of the same reads can differ from 1.0.2.
- Neutral names of the modes: **Overlap (CAP3-style)** (was "CAP3 (OLC)") and **Seed & Extend (BLAST-like)**; on the command line `overlap` and `seed`, while `cap3` and `blast` still work. "Trim Vectors (UniVec)" became **Trim Vector Primers** and uses the primer library.
- The coverage dock became the Analysis Panel; the FASTA, GenBank and PNG exports moved to *File → Export*, ORF A and ORF B to *View → Header Rows*.
- Only the visible part of the alignment is drawn, so long references scroll smoothly.
- The Windows and macOS packages no longer contain the FFmpeg multimedia plug-in.
- Release files no longer have the version in their names: `ChromaZ_Windows_Install.exe`, `ChromaZ_Windows_Portable.zip`, `ChromaZ_macOS_Install.dmg`, `ChromaZ_Linux_Install_amd64.deb`. So `https://github.com/zajakin/ChromaZ/releases/latest/download/<file>` always downloads the newest version; the version is on the release page, in *Help → About*, in the title of the Windows installer and in the package metadata.
- The macOS package is built on the `macos-15` runner image (GitHub retired `macos-14` on 2 November 2026) and declares macOS 11, the minimum of Qt 6.7, as its minimum version; before, the minimum followed the SDK of the build image.

### Fixed
- Projects in which a gap was deleted in a read open again, and a failed load no longer deletes the autosaved session.
- The consensus takes gaps into account: an insertion in a single read no longer adds a base.
- Changing Min Id% during an alignment no longer gives reads the alignment of other reads.
- A reverse-complemented longest read stays in the contig; the whole contig is turned instead.
- Opening many files is one undo step, and the undo history is limited in memory; undo while dragging a track is safe.
- A lack of memory for an alignment is reported as an error instead of "Alignment cancelled".
- *Clear Workspace* resets the mini-map and the statistics.
- Horizontal wheel and touchpad scrolling no longer zooms out, and zooming keeps the column under the mouse.
- Exported PNG images and *Copy Selection as Image* keep the name panel at the left edge without the mouse guide line; images over 32,767 px are refused with a hint instead of being cut.
- The PDF export reports a file that could not be written; the default file is in Documents.
- Search finds sequences across gap columns.
- Windows: the Visual C++ runtime is installed with ChromaZ, `ChromaZ.exe` has its icon and version information, and a silent installation to another folder is uninstalled completely.
- Linux: the `.deb` dependencies are taken from the build itself (the Qt and glibc versions it needs) and include the Qt platform plug-ins, the speech plug-in and `libxcb-cursor0`.
- Only the command-line options that change settings keep them from being saved: a session opened with just a file (for example *Open with*) saves the window layout and the recent files again.
- The screenshot and the icon files no longer clash on case-insensitive file systems.
- Only Latin letters go into sequences; FASTA/FASTQ records with the same name are no longer lost; the reference file no longer appears in *Open Recent*; PageUp, PageDown, Home and End scroll the alignment.
- Trimming or reverse-complementing a read and then cancelling the alignment no longer mixes up its letters and its trace; manual consensus edits survive recalculation; a manual row height is kept.
- Sequences use the system monospace font on Windows and macOS; the pinned name panel follows scrolling; a selection in an ORF row is treated as protein (BLASTp, copy, properties).
- Menu items and check boxes with «&» in their names (*Print & Export PDF Report…*, *Sequence & Protein Properties*, *Seed & Extend*, *ORF A & B*) showed it as an underlined shortcut letter; they show «&» now. Numbers in messages agree with their nouns («1 bookmark», «2 bookmarks»).
- Traces in the PDF report are no longer clipped and the page margins are counted once; SCF v2 files with `sample_size` 0 open; the alanine residue mass is 71.08; a project that cannot be saved reports why.

## [1.0.2] — 2026-10-24

### Added
- **Restriction analysis** with the REBASE enzyme list: enzyme selection, cut sites with labels above the consensus (degenerate and Type IIS sites) and a **virtual gel** of the consensus digest.
- **Vector trimming** (UniVec): sequencing primers and adapters removed from read ends.
- **Text-to-speech**: the selection is read aloud base by base, with a choice of voice and speed.
- **Properties** of the selection: GC content and profile, Tm (Wallace rule, GC formula, nearest-neighbour), molecular weight, Kyte-Doolittle hydrophobicity; **NCBI BLASTn** of the selection in the browser.
- **Printing** and the PDF report; annotated GenBank export of the consensus.
- **Background alignment** on all cores with a progress bar and *Cancel*; a real **progressive multiple alignment** (k-mer distances, UPGMA guide tree, profile alignment); consensus refinement rounds (*Refine*).
- **Mini-map** with the coverage, recent files, autosave with session restore, and a save prompt on exit.
- **Command-line options** and *Help → Command-line options…*.
- Chocolatey package **`chromaz`**.

### Changed
- Deleted bases stay in the read as a blank slot with their trace and survive re-alignment.
- `.ChromaZ` projects are zlib-compressed JSON; older projects still open.

### Fixed
- Loading a project checks the file before the workspace is cleared, so a damaged file no longer erases the open data.
- SCF reading; gaps in FASTA input.

## [1.0.1] — 2026-09-21

### Fixed
- Quality trimming.

## [1.0.0] — 2026-09-15

First release: contig assembly of Sanger reads with eight alignment algorithms or alignment to a FASTA/GenBank reference, automatic reverse-complement detection, four-colour chromatograms with Phred quality colours and rulers, quality trimming, six-frame translation with three genetic codes, IUPAC consensus, keyboard editing with undo and redo, SNP navigation, search, FASTA, PNG and PDF export, `.ChromaZ` projects. Packages for Debian/Ubuntu, Windows and macOS (universal binary for Apple Silicon and Intel).

[Unreleased]: https://github.com/zajakin/ChromaZ/compare/v1.2.1...HEAD
[1.2.1]: https://github.com/zajakin/ChromaZ/compare/v1.2.0...v1.2.1
[1.2.0]: https://github.com/zajakin/ChromaZ/compare/v1.1.0...v1.2.0
[1.1.0]: https://github.com/zajakin/ChromaZ/compare/v1.0.2...v1.1.0
[1.0.2]: https://github.com/zajakin/ChromaZ/compare/v1.0.1...v1.0.2
[1.0.1]: https://github.com/zajakin/ChromaZ/compare/v1.0.0...v1.0.1
[1.0.0]: https://github.com/zajakin/ChromaZ/releases/tag/v1.0.0
