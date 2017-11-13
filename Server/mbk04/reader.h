#pragma once

#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QVector>
#include <QDateTime>
#include <QTextStream>
#include <QDataStream>

#include <algorithm>

enum class Impulse : unsigned char
{
	DEFAULT    =  0,
	ZSTATE     = 'Z',
	LOW        = 'L',
	HIGH       = 'H',
	VAL_0      = '0',
	VAL_1      = '1',
	VAL_INGORE = 'N',
	VAL_OK     = '.'
};

QDataStream& operator<<(QDataStream& s, const Impulse& i);
QDataStream& operator>>(QDataStream& s, Impulse& i);

static const QString ALL_IMPULSE_VALS = QStringLiteral("ZLH01N");


typedef QVector<Impulse> Stimul_t;
typedef QVector<Stimul_t> StimulBatch_t;

QTextStream& operator<<(QTextStream& s, const Stimul_t& batch);

class SignalBatch_t
{
public:
	static const int DEVICE_CHANNELS = 64;
	static const int CACHE_MAGIC = 0xB00B2806;

	SignalBatch_t() : frequency(-1), nChannels(-1) {};

protected:
	qint32 frequency;
	qint32 nChannels;
	qint32 nDevices;

	StimulBatch_t stimuls;
public:
	virtual ~SignalBatch_t()
	{
		stimuls.clear();
	}

	virtual void WriteHeader(QDataStream& s) const
	{
		s << nChannels;
		s << nDevices;
		s << frequency;
	}

	virtual void WriteData(QDataStream& s) const
	{
		s << stimuls;
	}

	virtual void ReadHeader(QDataStream& s)
	{
		s >> nChannels;
		s >> nDevices;
		s >> frequency;
	}

	virtual void ReadData(QDataStream& s)
	{
		s >> stimuls;
	}

	const StimulBatch_t& getStimuls() const
	{
		return stimuls;
	}

	qint32 getChannels() const
	{
		return nChannels;
	}

	qint32 getDevices() const
	{
		return nDevices;
	}

	qint32 getFrequency() const
	{
		return frequency;
	}

	void setChannels(qint32 n)
	{
		if (n < 1)
			throw std::exception("Неверное число каналов"); // invalid number of channels
		
		if (nChannels != n) {
			nChannels = n;
			nDevices = (nChannels + DEVICE_CHANNELS - 1) / DEVICE_CHANNELS; // rounded up
			stimuls.clear();
		}
	}

	void setFrequency(qint32 freq)
	{
		if (freq < 1)
			throw std::exception("Неверное значение частоты"); // invalid frequency value

		frequency = freq;
	}

	void addEmptyLine()
	{
		stimuls.push_back(Stimul_t(nChannels, Impulse::VAL_OK));
	}

	Impulse getStimulBit(qint32 batchIdx, qint32 stimulIdx) const
	{
		if (batchIdx > stimuls.count())
			throw std::exception("Неверный номер строки");

		if (stimulIdx > nChannels)
			throw std::exception("Неверный номер канала");

		return stimuls[batchIdx][stimulIdx];
	}

	void setStimulBit(qint32 batchIdx, qint32 stimulIdx, Impulse value)
	{
		if (batchIdx > stimuls.count())
			throw std::exception("Неверный номер строки");

		if (stimulIdx > nChannels)
			throw std::exception("Неверный номер канала");

		stimuls[batchIdx][stimulIdx] = value;
	}
};

QDataStream& operator<<(QDataStream& s, const SignalBatch_t& v);
QDataStream& operator>>(QDataStream& s, SignalBatch_t& v);

class OutputBatch_t : public SignalBatch_t
{
protected:
	qint64 fileSize;

public:
	OutputBatch_t() : fileSize(0) {};

	void clearSettings()
	{
		frequency = nChannels = nDevices = 0;
		stimuls.clear();
	}

	void setChannels(qint32 n)
	{
		if (fileSize != 0)
			stimuls.reserve(fileSize / n); // приблизительное число строк
		SignalBatch_t::setChannels(n);
	}

	void loadFromFile(const QString& fname)
	{
		clearSettings();

		QFile inputFile(fname);
		if (inputFile.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			fileSize = inputFile.size();

			QTextStream in(&inputFile);
			in.setCodec("Windows-1251");
			while (!in.atEnd())
			{
				QString line = in.readLine();
				line = line.split("//")[0].trimmed();
				if (line.isEmpty())
					continue;

				QStringList tokens = line.split("=");
				if (tokens.size() != 2)
					throw std::exception("Ошибка в формате строки");

				QStringList trimmed_tokens;
				std::transform(tokens.begin(), tokens.end(), std::back_inserter(trimmed_tokens),
					[](const QString& str) {
					return str.trimmed().toUpper();
				});

				QString& keyword = trimmed_tokens[0];
				if (keyword.compare("ЧАСТОТА_ОТСЧЕТОВ") == 0)
				{
					setFrequency(trimmed_tokens[1].toInt());
				}
				else if (keyword.compare("ЧИСЛО_КАНАЛОВ") == 0)
				{
					setChannels(trimmed_tokens[1].toInt());
				}
				else if (keyword.compare("СТИМУЛЫ") == 0)
				{
					addLine(trimmed_tokens[1]);
				}
				else
					throw std::exception("Неизвестный параметр в файле конфигурации"); // unknown keyword

			}
			inputFile.close();
		}
		else
			throw std::exception("Ошибка открытия файла с конфигурацией"); // unable to open file
	}

	void loadFromFileAndCache(const QString& fname)
	{
#ifndef MBK04_NOCACHE
		QFileInfo srcInfo(fname);
		qint64 cacheStamp, modStamp = srcInfo.lastModified().toMSecsSinceEpoch();
		//qint64 cacheStamp = 0, modStamp = 0;

		QFile cache(fname + ".cache");
		if (cache.exists())
		{
			if (cache.open(QIODevice::ReadOnly))
			{
				QDataStream in(&cache);
				in >> cacheStamp;
				if (cacheStamp == modStamp)
				{
					in >> (*this);
					cache.close();
					return;
				}
				cache.close();
			}
		}
#endif
		loadFromFile(fname);
#ifndef MBK04_NOCACHE
		if (cache.open(QIODevice::WriteOnly | QIODevice::Truncate))
		{
			QDataStream out(&cache);
			out << modStamp;
			out << (*this);
			cache.close();
		}
#endif
	}
	
	static OutputBatch_t fromFile(const QString& fname)
	{
		OutputBatch_t ret;
		ret.loadFromFile(fname);
		return ret;
	};

	void addLine(const QString& input)
	{
		if (nChannels < 1)
			throw std::exception("Не установлено число каналов"); // channels count is not configured

		if (input.length() != nChannels)
			throw std::exception("Число стимулов не равно числу каналов"); // stimuls count does not match number of channels

		Stimul_t stimul;
		stimul.reserve(nChannels);

		for (QChar chr : input)
		{
			if (!ALL_IMPULSE_VALS.contains(chr))
				throw std::exception("Неверное значение кода воздействия"); // invalid impulse 
			Impulse pulse = static_cast<Impulse>(static_cast<char>(chr.unicode()));
			stimul.push_back(std::move(pulse));
		}
		stimuls.append(std::move(stimul));
	};
};


class BatchResult_t : public SignalBatch_t
{
	QDateTime timestamp;
	bool success;
	QString comment;
public:
	BatchResult_t() {}; 
	BatchResult_t(const OutputBatch_t& output)
	{
		setChannels(output.getChannels());
		setFrequency(output.getFrequency());
		for (int i = 0; i < output.getStimuls().count(); ++i)
			addEmptyLine();
	}

	void setComment(QString comm)
	{
		comment = comm;
	}

	void setResult(bool isOk)
	{
		success = isOk;
	}

	bool getResult() const
	{
		return success;
	}

	void setTimestamp(QDateTime dts)
	{
		timestamp = dts;
	}

	void SaveTo(const QString& fname)
	{
		QFile outputFile(fname);
		if (outputFile.open(QIODevice::WriteOnly | QIODevice::Text))
		{
			QTextStream out(&outputFile);
			out.setCodec("UTF-8");

			if (!comment.isEmpty())
				out << QString("// %1").arg(comment) << endl;

			out << QString("Дата_тестирования = ") << timestamp.toString() << endl;
			out << QString("Результат_тестирования = ");
			out << (success ? QString("НОРМА") : QString("НЕ НОРМА")) << endl;
			out << QString("Частота_отсчетов = ") << frequency << endl;
			out << QString("Число_каналов = ") << nChannels << endl;
			if (!success) 
			{
				for (Stimul_t stimul : stimuls)
				{
					out << QString("Отклики = ") << stimul << endl;
				};
			}
			outputFile.close();
		}
		else
			throw std::exception("Не удалось создать файл.");
	}
};