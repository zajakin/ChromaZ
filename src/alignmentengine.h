#ifndef ALIGNMENTENGINE_H
#define ALIGNMENTENGINE_H

#include <QString>

enum class AlignmentAlgorithm {
  OverlapCAP3     = 0, // перекрытие в духе CAP3 (OLC) — по умолчанию для ридов Сэнгера
    AffineGapBlock  = 1, // Gotoh Semi-Global (с аффинным штрафом)
    NeedlemanWunsch = 2, // Needleman-Wunsch Global (строгое глобальное)
    SmithWaterman   = 3, // Smith-Waterman Local (честное локальное)
    BlastSeedExtend = 4, // затравка k-мерами и расширение (в духе BLAST)
    BandedGlobal    = 5, // Banded DP (полосовое)
    Wavefront       = 6, // Wavefront (WFA)
    InternalClustal = 7, // Встроенный многосторонний Clustal-Style Progressive MSA
    Bowtie2         = 8, // внешняя программа Bowtie 2 — только с пользовательским референсом
    Minimap2        = 9  // внешняя программа minimap2 — только с пользовательским референсом
};

inline constexpr int kAlgorithmCount = 10;   // допустимые коды: 0 … kAlgorithmCount − 1

// Выравнивание выполняет внешняя программа (нужны пользовательский референс и сама программа).
inline bool isExternalAlgorithm(AlignmentAlgorithm a) {
  return a == AlignmentAlgorithm::Bowtie2 || a == AlignmentAlgorithm::Minimap2;
}

class AlignmentEngine {
public:
  enum class RcMode {
    Auto,
    ForceForward,
    ForceReverse
  };
  
  struct AlignmentResult {
    QString alignedRef;
    QString alignedRead;
    int score = 0;
    double identity = 0.0;
    bool isReverseComplement = false;
  };
  
  // Идентичность по области перекрытия (0, если перекрытие слишком мало).
  static double overlapIdentity(const QString &alignedRef, const QString &alignedRead);

  static AlignmentResult alignSemiGlobal(const QString &ref, const QString &read, 
                                         AlignmentAlgorithm algo = AlignmentAlgorithm::OverlapCAP3,
                                         RcMode rcMode = RcMode::Auto);
};

using AlignmentResult = AlignmentEngine::AlignmentResult;

#endif // ALIGNMENTENGINE_H
