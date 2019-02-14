#pragma once

#include <vector>
#include <algorithm>
#include <QString>
#include <QDataStream>
#include <easy_frame_io.h>

class Spectrum
{
public:
	typedef std::vector<double> values_t;

	Spectrum(int size, double _freq_step) : n_data{ 0 }, freq_step{ _freq_step }
	{
		res_str.resize(size);
	}

	Spectrum(const QString& fn) : n_data{ 1 }
	{
		QFile in_file(fn);
		if (!in_file.open(QIODevice::ReadOnly))
			throw std::exception("Failed to open spectrum!");
		QDataStream in_stream(&in_file);

		int sig = 0, spec_size = 0;
		in_stream >> sig;

		if (sig != SPECTRUM_SIG)
			throw std::exception("Invalid SPECTRUM signature!");

		in_stream >> freq_step;
		in_stream >> spec_size;

		res_str.resize(spec_size);
		for (int i = 0; i < spec_size; ++i)
		{
			in_stream >> res_str[i];
		}

		in_file.close();
	}

	double getPower(double f_min, double f_max) const
	{
		if ((f_max <= f_min) || (f_min < 0))
			throw std::exception("Некорректные значения частот!");

		int freq_idx_min{ static_cast<int>(f_min / getResolution()) }, freq_idx_max{ static_cast<int>(f_max / getResolution()) };

		if (freq_idx_max > get().size())
			throw std::exception("Частота за пределами спектра!");

		return std::accumulate(get().cbegin() + freq_idx_min, get().cbegin() + freq_idx_max, 0.);
	}

	void add_partial(const values_t& fft_res)
	{
		assert(fft_res.size() == res_str.size());
		std::transform(res_str.begin(), res_str.end(), fft_res.begin(), res_str.begin(), [](const double& accum, const double& add){
			return (accum + add);
		});

		n_data++;
	}

	void normalize()
	{
		if (n_data < 2)
			return;

		const double total_frame_div = static_cast<double>(n_data);
		std::for_each(res_str.begin(), res_str.end(), [&](double& _val){
			_val /= total_frame_div;
		});

		n_data = 1;
	}

	bool save(const QString& fn) const
	{
		QFile out_file(fn);
		if (!out_file.open(QIODevice::WriteOnly))
			return false;

		QDataStream out_stream(&out_file);
		out_stream << SPECTRUM_SIG;
		out_stream << freq_step;
		out_stream << res_str.size();

		for (auto itr = res_str.cbegin(), end(res_str.cend()); itr != end; ++itr)
			out_stream << *itr;

		out_file.close();
		return true;
	}

	bool saveCsv(const QString& fn) const
	{
		QFile out_file_csv(fn);
		if (!out_file_csv.open(QIODevice::WriteOnly | QIODevice::Text))
			return false;

		QTextStream out_stream_csv(&out_file_csv);
		out_stream_csv.setLocale(QLocale{ QLocale::Russian, QLocale::Russia });
		out_stream_csv.setRealNumberNotation(QTextStream::ScientificNotation);
		out_stream_csv.setRealNumberPrecision(20);

		out_stream_csv << "frequency;magnitude\n";
		int freq_count = 0;
		for (auto itr = res_str.cbegin(), end(res_str.cend()); itr != end; ++itr, ++freq_count)
			out_stream_csv << freq_count * freq_step << ";" << *itr << "\n";

		out_file_csv.close();
		return true;
	}

	const values_t& get() const
	{
		return res_str;
	}

	int getN() const
	{
		return n_data;
	}

	double getResolution() const
	{
		return freq_step;
	}

protected:
	static const int SPECTRUM_SIG = 0x13372806;

	values_t res_str;
	int n_data;
	double freq_step;
};

class CachingStorage
{
public:
	CachingStorage(const QString& fname, const QByteArray& key) : 
		can_read(false), can_write(false), touched(false)
	{
		filename = fname;
		cache_key = key;

		file.setFileName(fname);
		if (file.open(QIODevice::ReadOnly))
		{
			data_stream.setDevice(&file);
			try
			{
				QByteArray tmp_sig;
				data_stream >> tmp_sig;
				if (tmp_sig == key)
					can_read = true;
				else
					invalidate();
			}
			catch (std::exception&)
			{
				invalidate();
			}
		}
		else
			prepareForWrite();
	}

	~CachingStorage()
	{
		if (file.isOpen())
			file.close();

		if (!touched)
			file.remove();
	}

	bool isReadable() const
	{
		return can_read;
	}

	bool isWriteable() const
	{
		return can_write;
	}

	void invalidate()
	{
		remove();
		prepareForWrite();
	}

	void remove()
	{
		can_read = false;
		can_write = false;
		if (file.isOpen())
			file.close();

		file.remove();
	}

	QDataStream& getStream()
	{
		touched = true;
		return data_stream;
	}

	static QByteArray getFileListDTSHash(const QStringList& fnames)
	{
		//quint64 ret = 0LL;
		QByteArray key = "frame";

		QMessageAuthenticationCode hasher(QCryptographicHash::Sha1, key);
		QFileInfo srcInfo;
		foreach(const QString& fname, fnames)
		{
			srcInfo.setFile(fname);
			if (!srcInfo.exists())
				throw std::exception("Файл не существует!");

			qint64 modStamp = srcInfo.lastModified().toMSecsSinceEpoch();
			qint64 fileSize = srcInfo.size();

			hasher.addData(reinterpret_cast<char*>(&modStamp), sizeof(modStamp));
			hasher.addData(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));
		}

		return hasher.result();
	}

	static QByteArray getFileContents(const QString& fname)
	{
		QFile in_file(fname);

		if (!in_file.open(QIODevice::ReadOnly))
			throw std::exception("Ошибка открытия файла!");

		QByteArray ret = in_file.readAll();
		in_file.close();

		return ret;
	}

protected:
	void prepareForWrite()
	{
		can_write = file.open(QIODevice::WriteOnly);
		if (!can_write)
			return;

		data_stream.setDevice(nullptr);
		data_stream.setDevice(&file);
		data_stream << cache_key;
	}

	bool can_read;
	bool can_write;
	bool touched;
	QString filename;
	QFile file;
	QByteArray cache_key;
	QDataStream data_stream;
};

class FrameSeriesMath
{
public:
	typedef QVector<double> FrameData;

	FrameSeriesMath(const QString& path, const QString& pattern, const PictStruct* mode) : pic_mode(mode)
	{
		QDir vx_dir(path);
		QString in_path = vx_dir.absolutePath() + "/";
		files = vx_dir.entryList(QStringList() << pattern, QDir::NoDotAndDotDot | QDir::Files, QDir::Type | QDir::Name | QDir::IgnoreCase);
		if (files.empty())
			return;

		for (QString& fn : files)
			fn.prepend(in_path);

		init_cache_fns(in_path);
		process();
	}

	FrameSeriesMath(const QStringList& fnames, const PictStruct* mode) : pic_mode(mode)
	{
		files = fnames;
		if (files.empty())
			return;

		// TODO: use better hash
		QString crc_key_str = files.join(QChar(';'));
		QByteArray crc_key_bytes = crc_key_str.toLocal8Bit();
		quint16 crc = qChecksum(crc_key_bytes.data(), crc_key_bytes.length());
		series_suffix = QString::number(crc, 16);

		QString in_path = QFileInfo(files[0]).absoluteDir().absolutePath() + "/";
		init_cache_fns(in_path);
		process();
	}

	qint32 n_files() const
	{
		return files.length();
	}

	const QStringList& get_files() const
	{
		return files;
	}

	FrameData get_sd()
	{
		return sd_frame;
	}

	FrameData get_avg()
	{
		return avg_frame;
	}

	QString get_series_suffix()
	{
		return series_suffix;
	}

protected:
	void init_cache_fns(const QString& dir_path)
	{
		avg_cache_fn = QString("%1/frame_avg_%2_%3.cache").arg(dir_path).arg(pic_mode->name).arg(series_suffix);
		sd_cache_fn = QString("%1/frame_sd_%2_%3.cache").arg(dir_path).arg(pic_mode->name).arg(series_suffix);
	}

	void process()
	{
		QByteArray series_hash = CachingStorage::getFileListDTSHash(files);
		p_sd_cache = std::make_unique<CachingStorage>(sd_cache_fn, series_hash);
		p_avg_cache = std::make_unique<CachingStorage>(avg_cache_fn, series_hash);

		if (!load())
		{
			p_sd_cache->invalidate();
			p_avg_cache->invalidate();
			calculate();
			save();
		}
	}

	void calculate()
	{
		sd_frame.clear();
		avg_frame.clear();
		sd_frame.resize(pic_mode->n_pix);
		avg_frame.resize(pic_mode->n_pix);

		for (QString& fname : files)
		{
			Q10File frame{ fname, pic_mode };
			if (!frame.open(false))
				throw std::logic_error("Ошибка чтения кадра!");

			if (!frame.is_open())
				return;

			for (int i_subframe = 0; i_subframe < frame.get_n_subframes(); i_subframe++)
			{
				const Q10File::DataElement* p_subframe_data = frame.get_subframe_data_ptr(i_subframe);

				for (int i_pix = 0; i_pix < pic_mode->n_pix; ++i_pix)
				{
					double pix_val = static_cast<double>(p_subframe_data[i_pix]);
					avg_frame[i_pix] += pix_val;
					sd_frame[i_pix] += pix_val * pix_val;
				}
			}
		}

		const int total_frame_count = n_files() * pic_mode->kadr_count;
		if (total_frame_count <= 1)
			throw std::logic_error("Недостаточное число кадров!");

		for (int i_pix = 0; i_pix < pic_mode->n_pix; i_pix++)
		{
			avg_frame[i_pix] /= static_cast<double>(total_frame_count);
			sd_frame[i_pix] = std::sqrt(static_cast<double>(sd_frame[i_pix] - avg_frame[i_pix] * avg_frame[i_pix] * total_frame_count) / static_cast<double>(total_frame_count - 1));
		}

	}

	bool load()
	{
		if (!(p_sd_cache->isReadable()) || !(p_avg_cache->isReadable()))
			return false;

		try
		{
			QDataStream& sd_cache = p_sd_cache->getStream();
			sd_cache.setFloatingPointPrecision(QDataStream::DoublePrecision);
			sd_cache >> sd_frame;

			QDataStream& avg_cache = p_avg_cache->getStream();
			avg_cache.setFloatingPointPrecision(QDataStream::DoublePrecision);
			avg_cache >> avg_frame;
		}
		catch (std::exception&)
		{
			return false;
		}

		return true;
	}

	bool save()
	{
		if (!(p_sd_cache->isWriteable()) || !(p_avg_cache->isWriteable()))
			return false;

		QDataStream& sd_cache = p_sd_cache->getStream();
		sd_cache.setFloatingPointPrecision(QDataStream::DoublePrecision);
		sd_cache << sd_frame;

		QDataStream& avg_cache = p_avg_cache->getStream();
		avg_cache.setFloatingPointPrecision(QDataStream::DoublePrecision);
		avg_cache << avg_frame;

		return true;
	}

	QStringList files;
	QString series_suffix;
	FrameData sd_frame, avg_frame;
	std::unique_ptr<CachingStorage>	p_sd_cache, p_avg_cache;
	QString sd_cache_fn, avg_cache_fn;
	const PictStruct* pic_mode;
};