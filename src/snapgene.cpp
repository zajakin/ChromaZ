// Файлы SnapGene .dna (шаг 6.15). Формат — последовательность пакетов «тип u8 — длина u32
// big-endian — данные» (описан в открытой реализации Biopython Bio/SeqIO/SnapGeneIO.py; код не
// заимствован). Только QtCore.
#include "ab1parser.h"
#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QXmlStreamReader>
#include <algorithm>

namespace {
// Сообщения для окна (контекст перевода SnapGene); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(SnapGene)
};
} // namespace

namespace {

constexpr qint64 kMaxFileBytes = 50LL * 1024 * 1024;

QString stripHtml(QString text) {
  static const QRegularExpression tags(QStringLiteral("<[^>]*>"));
  text.remove(tags);
  text.replace(QLatin1String("&lt;"), QLatin1String("<")).replace(QLatin1String("&gt;"), QLatin1String(">"))
      .replace(QLatin1String("&quot;"), QLatin1String("\"")).replace(QLatin1String("&amp;"), QLatin1String("&"));
  return text.simplified();
}

// «a-b» → пара чисел; false — не так.
bool parseRange(const QString &range, int &a, int &b) {
  const QStringList p = range.split(QLatin1Char('-'));
  if (p.size() != 2) return false;
  bool ok1 = false, ok2 = false;
  a = p[0].trimmed().toInt(&ok1);
  b = p[1].trimmed().toInt(&ok2);
  return ok1 && ok2;
}

// Пакет 0x0A: аннотации. Segment range «a-b» — с 1 включительно; начало больше конца — переход через
// начало кольца (две части); type="gap" — пропускается.
std::vector<SeqFeature> parseFeatures(const QByteArray &xml, int seqLen) {
  std::vector<SeqFeature> out;
  QXmlStreamReader r(xml);
  SeqFeature cur;
  bool inFeature = false;
  QString qName;
  while (!r.atEnd()) {
    r.readNext();
    if (r.isStartElement()) {
      const auto at = r.attributes();
      if (r.name() == QLatin1String("Feature")) {
        cur = SeqFeature();
        inFeature = true;
        cur.type = at.value("type").toString();
        cur.name = stripHtml(at.value("name").toString());
        cur.reverse = at.value("directionality").toString() == QLatin1String("2");
      } else if (inFeature && r.name() == QLatin1String("Segment")) {
        if (at.value("type").toString() == QLatin1String("gap")) continue;
        int a = 0, b = 0;
        if (!parseRange(at.value("range").toString(), a, b) || a < 1 || b < 1 || a > seqLen || b > seqLen) continue;
        if (a <= b) cur.parts.push_back({a - 1, b});
        else { cur.parts.push_back({a - 1, seqLen}); cur.parts.push_back({0, b}); }   // через начало кольца
      } else if (inFeature && r.name() == QLatin1String("Q")) {
        qName = at.value("name").toString();
      } else if (inFeature && r.name() == QLatin1String("V") && !qName.isEmpty()) {
        QString v = at.hasAttribute("text") ? stripHtml(at.value("text").toString()) : at.value("int").toString();
        if (!v.isEmpty() && qName != QLatin1String("translation")) cur.qualifiers.emplace_back(qName, v);
      }
    } else if (r.isEndElement()) {
      if (r.name() == QLatin1String("Q")) qName.clear();
      else if (r.name() == QLatin1String("Feature") && inFeature) {
        inFeature = false;
        if (cur.type.isEmpty() || cur.parts.empty() || static_cast<int>(cur.parts.size()) > SeqFeatures::kMaxParts) continue;
        if (cur.name.isEmpty()) cur.name = SeqFeatures::featureName(cur.type, cur.qualifiers);
        bool ok = false;
        const int cs = cur.qualifier(QStringLiteral("codon_start")).toInt(&ok);
        if (ok && cs >= 1 && cs <= 3) cur.codonStart = cs;
        const int tt = cur.qualifier(QStringLiteral("transl_table")).toInt(&ok);
        if (ok && tt > 0) cur.translTable = tt;
        if (static_cast<int>(out.size()) < SeqFeatures::kMaxFeatures) out.push_back(cur);
      }
    }
  }
  return out;
}

// Пакет 0x05: праймеры. BindingSite location «a-b» сдвинут на 1 относительно аннотаций: [a, b+1).
// Без атрибута sequence — участок последовательности по первому сайту (boundStrand 1 — обратная цепь).
std::vector<std::pair<QString, QString>> parsePrimers(const QByteArray &xml, const QString &seq) {
  std::vector<std::pair<QString, QString>> out;
  QXmlStreamReader r(xml);
  QString name, pseq;
  bool inPrimer = false, siteTaken = false;
  while (!r.atEnd()) {
    r.readNext();
    if (r.isStartElement()) {
      const auto at = r.attributes();
      if (r.name() == QLatin1String("Primer")) {
        inPrimer = true;
        siteTaken = false;
        name = stripHtml(at.value("name").toString());
        pseq = at.value("sequence").toString().toUpper();
      } else if (inPrimer && r.name() == QLatin1String("BindingSite") && pseq.isEmpty() && !siteTaken) {
        int a = 0, b = 0;
        if (parseRange(at.value("location").toString(), a, b) && a >= 0 && b >= a && b < seq.size()) {
          pseq = seq.mid(a, b - a + 1).toUpper();
          if (at.value("boundStrand").toString() == QLatin1String("1")) pseq = Ab1Parser::reverseComplement(pseq);
          siteTaken = true;
        }
      }
    } else if (r.isEndElement() && r.name() == QLatin1String("Primer") && inPrimer) {
      inPrimer = false;
      QString clean;
      for (QChar c : pseq) if (c.isLetter()) clean += c.toUpper();
      if (!name.isEmpty() && !clean.isEmpty()) out.emplace_back(name, clean);
    }
  }
  return out;
}

} // namespace

std::vector<SequenceRecord> SequenceFileParser::parseSnapGene(const QString &filePath, QString *error) {
  auto fail = [error](const QString &why) { if (error) *error = why; return std::vector<SequenceRecord>(); };
  QFile f(filePath);
  if (!f.open(QIODevice::ReadOnly)) return fail(Text::tr("The file could not be opened."));
  if (f.size() > kMaxFileBytes) return fail(Text::tr("The file is larger than 50 MB."));
  const QByteArray buf = f.readAll();
  const qint64 n = buf.size();
  const uchar *p = reinterpret_cast<const uchar *>(buf.constData());
  qint64 off = 0;
  bool first = true, gotDna = false;
  SequenceRecord rec;
  QByteArray featureXml, primerXml;
  while (off < n) {
    if (off + 5 > n) return fail(Text::tr("The file is damaged (a truncated packet header)."));
    const int type = p[off];
    const quint32 len = (quint32(p[off + 1]) << 24) | (quint32(p[off + 2]) << 16) | (quint32(p[off + 3]) << 8) | quint32(p[off + 4]);
    off += 5;
    if (qint64(len) > n - off) return fail(Text::tr("The file is damaged (a packet is longer than the rest of the file)."));
    const QByteArray data = buf.mid(off, len);
    off += len;
    if (first) {   // первый пакет — 0x09 «SnapGene» и три u16
      if (type != 0x09 || data.size() < 8 || !data.startsWith("SnapGene")) return fail(Text::tr("This is not a SnapGene .dna file."));
      first = false;
      continue;
    }
    switch (type) {
    case 0x00: {   // ДНК: флаги (бит 0 — кольцевая), затем последовательность
      if (data.isEmpty()) return fail(Text::tr("The DNA packet is empty."));
      rec.circular = (uchar(data[0]) & 1) != 0;
      QString seq;
      seq.reserve(data.size() - 1);
      for (int i = 1; i < data.size(); ++i) {
        const char c = data[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) seq += QChar(c).toUpper();
      }
      rec.data.sequence = seq;
      gotDna = true;
      break;
    }
    case 0x0A: featureXml = data; break;
    case 0x05: primerXml = data; break;
    default: break;   // прочие пакеты не нужны
    }
  }
  if (first) return fail(Text::tr("This is not a SnapGene .dna file."));
  if (!gotDna || rec.data.sequence.isEmpty()) return fail(Text::tr("The file has no DNA sequence."));
  rec.name = QFileInfo(filePath).completeBaseName();
  rec.data.isValid = true;
  if (!featureXml.isEmpty()) rec.features = parseFeatures(featureXml, static_cast<int>(rec.data.sequence.size()));
  if (!primerXml.isEmpty()) rec.primers = parsePrimers(primerXml, rec.data.sequence);
  return {rec};
}
