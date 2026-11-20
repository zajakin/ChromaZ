#ifndef SEQEXPORT_H
#define SEQEXPORT_H

#include <QByteArray>
#include <QString>
#include <vector>
#include "ab1parser.h"

// Экспорт последовательностей (шаг 6.12): FASTA, FASTQ, SCF v3. Только QtCore.
namespace SeqExport {

struct Record {
  QString name;
  QString seq;
  std::vector<int> quality;   // по основанию; пусто — нет данных
};

// FASTA с переносом строк по lineLength символов.
QString fasta(const std::vector<Record> &records, int lineLength = 60);

// FASTQ, качество Phred+33 (0…93); основания без качества — Q20 (defaultUsed — было ли такое).
QString fastq(const std::vector<Record> &records, bool *defaultUsed = nullptr);
QString qualityString(const std::vector<int> &quality, int length, bool *defaultUsed = nullptr);

// Хроматограмма в формате SCF v3 (в той ориентации, в какой данные): заголовок 128 байт, отсчёты
// каналов A, C, G, T по 16 бит big-endian с двойным разностным кодированием (значения больше 65535
// ограничиваются), пики u32[N], вероятности A, C, G, T u8[N] (качество — в канале названного
// основания), буквы [N], резерв 3·N, комментарий «NAME=<имя>\n» с завершающим нулём. Удалённые
// основания (пробел) выбрасываются вместе с пиком и качеством.
QByteArray scfV3(const Ab1Data &data, const QString &name);

// Запись файла целиком (через QSaveFile); false — с причиной в error.
bool writeFile(const QString &path, const QByteArray &bytes, QString *error = nullptr);

} // namespace SeqExport

#endif // SEQEXPORT_H
