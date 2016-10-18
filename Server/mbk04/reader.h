#pragma once

#include <QFile>
#include <QString>
#include <QVector>
#include <QDateTime>
#include <QTextStream>

#include <algorithm>

enum class Impulse 
{
	DEFAULT    =  0,
	ZSTATE     = 'Z',
	LOW        = 'L',
	HIGH       = 'H',
	VAL_0      = '0',
	VAL_1      = '1',
	VAL_INGORE = 'N'
};

static const QString ALL_IMPULSE_VALS = QStringLiteral("ZLH01N");


typedef QVector<Impulse> Stimul_t;
typedef QVector<Stimul_t> StimulBatch_t;

QTextStream& operator<<(QTextStream& s, const Stimul_t& batch);

class SignalBatch_t
{
public:
	SignalBatch_t() : frequency(-1), nChannels(-1) {};
protected:
	qint32 frequency;
	qint32 nChannels;
	StimulBatch_t stimuls;
public:
	void setChannels(qint32 n)
	{
		if (n < 1)
			throw; // invalid number of channels
		
		if (nChannels != n) {
			nChannels = n;
			stimuls.clear();
		}
	}

	void setFrequency(qint32 freq)
	{
		if (freq < 1)
			throw; // invalid frequency value

		frequency = freq;
	}
};

class OutputBatch_t : public SignalBatch_t
{
public:
	OutputBatch_t() {};

	static OutputBatch_t fromFile(const QString& fname)
	{
		OutputBatch_t ret;

		QFile inputFile(fname);
		if (inputFile.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream in(&inputFile);
			in.setCodec("UTF-8");
			while (!in.atEnd())
			{
				QString line = in.readLine();
				line = line.split("//")[0].trimmed();
				if (line.isEmpty())
					continue;

				QStringList tokens = line.split("=");
				if (tokens.size() != 2)
					throw;

				QStringList trimmed_tokens;
				std::transform(tokens.begin(), tokens.end(), std::back_inserter(trimmed_tokens),
					[](const QString& str) {
					return str.trimmed().toUpper();
				});

				QString& keyword = trimmed_tokens[0];
				if (keyword.compare(QStringLiteral("×ÀÑÒÎÒÀ_ÎÒÑ×ÅÒÎÂ")) == 0)
				{
					ret.setFrequency(trimmed_tokens[1].toInt());
				}
				else if (keyword.compare(QStringLiteral("×ÈÑËÎ_ÊÀÍÀËÎÂ")) == 0)
				{
					ret.setChannels(trimmed_tokens[1].toInt());
				}
				else if (keyword.compare(QStringLiteral("ÑÒÈÌÓËÛ")) == 0)
				{
					ret.addLine(trimmed_tokens[1].toUpper());
				}
				else
					throw; // unknown keyword

			}
			inputFile.close();
		}
		else
			throw; // unable to open file
		return ret;
	};

	void addLine(const QString& input)
	{
		if (nChannels < 1)
			throw; // channels count is not configured

		if (input.length() != nChannels)
			throw; // stimuls count does not match number of channels

		Stimul_t stimul;
		stimul.reserve(nChannels);

		for (QChar chr : input)
		{
			if (!ALL_IMPULSE_VALS.contains(chr))
				throw; // invalid impulse 
			Impulse pulse = static_cast<Impulse>(static_cast<char>(chr.unicode()));
			stimul.push_back(pulse);
		}
		stimuls.push_back(stimul);
	};
};


class BatchResult_t : public SignalBatch_t
{
	QDateTime timestamp;
	bool success;
	QString comment;
public:
	void setComment(QString comm)
	{
		comment = comm;
	}

	void setResult(bool isOk)
	{
		success = isOk;
	}

	void setTimestamp(QDateTime dts)
	{
		timestamp = dts;
	}

	void SaveTo(const QString& fname)
	{
		QFile outputFile(fname);
		if (outputFile.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream out(&outputFile);
			out.setCodec("UTF-8");

			if (!comment.isEmpty())
				out << QString("// %1").arg(comment) << endl;

			out << "Äàòà_òåñòèðîâàíèÿ = " << timestamp.toString() << endl;
			out << "Ðåçóëüòàò_òåñòèðîâàíèÿ = ";
			out << (success ? "ÍÎÐÌÀ" : "ÍÅ ÍÎÐÌÀ") << endl;
			out << "×àñòîòà_îòñ÷åòîâ = " << frequency << endl;
			out << "×èñëî_êàíàëîâ = " << nChannels << endl;
			for (Stimul_t stimul : stimuls)
			{
				out << "Îòêëèêè = " << stimul << endl;
			};

		}
	}
};