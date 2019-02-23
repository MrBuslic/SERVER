#pragma once

#include <vector>
#include <algorithm>
#include <vector>
#include <queue>
#include <set>

#include <QString>
#include <QDataStream>

#include <easy_frame_io.h>


///////////////////////////////////////////////////////////////////////////////////////////////////////////

template<typename value_type>
class fixed_max_queue_v4
{
public:
	fixed_max_queue_v4(uint32_t sample_size_, uint32_t n_samples_) :
		sample_size(sample_size_), n_samples(n_samples_), min_values(std::make_unique<value_type[]>(n_samples_))
	{
		storage = std::unique_ptr<value_type[]>(new value_type[sample_size * n_samples]);
		std::fill(&min_values[0], &min_values[n_samples], (std::numeric_limits<value_type>::min)());
		std::fill(sample_ptr(0), sample_ptr(n_samples), (std::numeric_limits<value_type>::min)());
	}

	fixed_max_queue_v4(const fixed_max_queue_v4&) = delete;

	inline value_type& get_min(const uint32_t iSample)
	{
		return min_values[iSample];
	}

	inline value_type* sample_ptr(const uint32_t iSample) const
	{
		return &storage[iSample * sample_size];
	}

	void push(const uint32_t iSample, const value_type& v)
	{
		value_type& min_value = get_min(iSample);
		if (min_value > v)
			return;

		auto minIt = std::min_element(sample_ptr(iSample), sample_ptr(iSample + 1));
		*minIt = v;
		min_value = *std::min_element(sample_ptr(iSample), sample_ptr(iSample + 1));
	}

	void seal()
	{
		for (uint32_t i = 0; i < n_samples; ++i)
			seal(i);
	}

	void seal(const uint32_t iSample)
	{
		std::sort(sample_ptr(iSample), sample_ptr(iSample + 1));

		auto minItr = std::find_if_not(sample_ptr(iSample), sample_ptr(iSample + 1), [](const value_type& v){
			return (v == (std::numeric_limits<value_type>::min)());
		});

		value_type& min_value = get_min(iSample);
		if (minItr == sample_ptr(iSample + 1))
			min_value = (std::numeric_limits<value_type>::min)();
		else
			min_value = *minItr;
	}

	void dump()
	{
		for (int i = 0; i < n_samples; ++i)
		{
			std::cout << "sample#" << i << " :";
			dump(i);
		}
	}

	void dump(const uint32_t iSample)
	{
		std::cout << "(min=" << get_min(iSample) << ") ";
		auto pSample = sample_ptr(iSample);
		for (uint32_t i = 0; i < sample_size; ++i)
			std::cout << pSample[i] << " ";
		std::cout << std::endl;
	}

	bool is_valid(const uint32_t iSample, const value_type& v)
	{
		if (get_min(iSample) == (std::numeric_limits<value_type>::min)())
			return true;

		auto p = std::equal_range(sample_ptr(iSample), sample_ptr(iSample + 1), v);
		if ((p.first != sample_ptr(iSample + 1)) && (*p.first == v))
		{
			//std::cout << "max#" << iSample << " popping " << v << std::endl;
			//dump(iSample);

			*p.first = (std::numeric_limits<value_type>::min)();
			seal(iSample);

			//dump(iSample);
			return false;
		}

		return true;
	}

protected:
	std::unique_ptr<value_type[]> storage;
	std::unique_ptr<value_type[]> min_values;
	uint32_t sample_size, n_samples;
};


template<typename value_type>
class fixed_min_queue_v4
{
public:
	fixed_min_queue_v4(uint32_t sample_size_, uint32_t n_samples_) :
		sample_size(sample_size_), n_samples(n_samples_), max_values(std::make_unique<value_type[]>(n_samples_))
	{
		storage = std::unique_ptr<value_type[]>(new value_type[sample_size * n_samples]);
		std::fill(&max_values[0], &max_values[n_samples], (std::numeric_limits<value_type>::max)());
		std::fill(sample_ptr(0), sample_ptr(n_samples), (std::numeric_limits<value_type>::max)());
	}

	fixed_min_queue_v4(const fixed_min_queue_v4&) = delete;

	inline value_type& get_max(const uint32_t iSample)
	{
		return max_values[iSample];
	}

	inline value_type* sample_ptr(const uint32_t iSample) const
	{
		return &storage[iSample * sample_size];
	}

	void push(const uint32_t iSample, const value_type& v)
	{
		value_type& max_value = get_max(iSample);
		if (max_value < v)
			return;

		auto maxIt = std::max_element(sample_ptr(iSample), sample_ptr(iSample + 1));
		*maxIt = v;
		max_value = *std::max_element(sample_ptr(iSample), sample_ptr(iSample + 1));
	}

	void seal()
	{
		for (uint32_t i = 0; i < n_samples; ++i)
			seal(i);
	}

	void seal(const uint32_t iSample)
	{
		std::sort(sample_ptr(iSample), sample_ptr(iSample + 1));

		auto maxItr = std::find_if_not(sample_ptr(iSample), sample_ptr(iSample + 1), [](const value_type& v){
			return (v == (std::numeric_limits<value_type>::max)());
		});

		value_type& max_value = get_max(iSample);
		if (maxItr == sample_ptr(iSample + 1))
			max_value = (std::numeric_limits<value_type>::max)();
		else
			max_value = *maxItr;
	}

	void dump()
	{
		for (uint32_t i = 0; i < n_samples; ++i)
		{
			std::cout << "sample#" << i << " :";
			dump(i);
		}
	}

	void dump(const uint32_t iSample)
	{
		std::cout << "(max=" << get_max(iSample) << ") ";
		auto pSample = sample_ptr(iSample);
		for (uint32_t i = 0; i < sample_size; ++i)
			std::cout << pSample[i] << " ";
		std::cout << std::endl;
	}

	bool is_valid(const uint32_t iSample, const value_type& v)
	{
		if (get_max(iSample) == (std::numeric_limits<value_type>::max)())
			return true;

		auto p = std::equal_range(sample_ptr(iSample), sample_ptr(iSample + 1), v);
		if ((p.first != sample_ptr(iSample + 1)) && (*p.first == v))
		{
			//std::cout << "min#" << iSample << " popping " << v << std::endl;
			//dump(iSample);
			*p.first = (std::numeric_limits<value_type>::max)();
			seal(iSample);
			//dump(iSample);
			return false;
		}

		return true;
	}

protected:
	std::unique_ptr<value_type[]> storage;
	std::unique_ptr<value_type[]> max_values;
	uint32_t sample_size, n_samples;
};



template <typename element_type_>
class NthPercentileFilter_v3
{
public:
	typedef element_type_ element_type;

	NthPercentileFilter_v3(uint32_t sample_size, uint32_t n_samples) : maxQ{ max_queue_t{ sample_size, n_samples } }, minQ{ min_queue_t{ sample_size, n_samples } } {};

	NthPercentileFilter_v3(const NthPercentileFilter_v3&) = delete;

	void observe(uint32_t iSample, const element_type& value)
	{
		maxQ.push(iSample, value);
		minQ.push(iSample, value);
	}

	void seal()
	{
		maxQ.seal();
		minQ.seal();
	}

	bool is_valid(uint32_t iSample, const element_type& value)
	{
		return maxQ.is_valid(iSample, value) && minQ.is_valid(iSample, value);
	}

protected:
	typedef fixed_max_queue_v4<element_type> max_queue_t;
	typedef fixed_min_queue_v4<element_type> min_queue_t;
	max_queue_t maxQ;
	min_queue_t minQ;
};


///////////////////////////////////////////////////////////////////////////////////////////////////////////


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

		unsigned int freq_idx_min{ static_cast<unsigned int>(f_min / getResolution()) }, freq_idx_max{ static_cast<unsigned int>(f_max / getResolution()) };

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

	static QByteArray getFileListDTSHash(const QStringList& fnames, const QString& extra_key = "")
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

		if (!extra_key.isEmpty())
		{
			hasher.addData(extra_key.toLocal8Bit());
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

class IFrameSeriesMath
{
public:
	typedef QVector<double> FrameData;

	virtual ~IFrameSeriesMath() {};
	virtual FrameData get_sd() = 0;
	virtual FrameData get_avg() = 0;
	virtual void process() = 0;
	virtual qint32 n_files() const = 0;

protected:
	virtual QByteArray get_hash_key() const = 0;
	virtual void calculate() = 0;
};

class FrameSeriesMath : public IFrameSeriesMath
{
public:

	virtual ~FrameSeriesMath() {};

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
		//process();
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
		//process();
	}

	qint32 n_files() const override
	{
		return files.length();
	}

	const QStringList& get_files() const
	{
		return files;
	}

	FrameData get_sd() override
	{
		return sd_frame;
	}

	FrameData get_avg() override
	{
		return avg_frame;
	}

	QString get_series_suffix()
	{
		return series_suffix;
	}

	void process() override
	{
		QByteArray series_hash = get_hash_key();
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

protected:
	virtual QByteArray get_hash_key() const override
	{
		return CachingStorage::getFileListDTSHash(files);
	}

	void init_cache_fns(const QString& dir_path)
	{
		avg_cache_fn = QString("%1/frame_avg_%2_%3.cache").arg(dir_path).arg(pic_mode->name).arg(series_suffix);
		sd_cache_fn = QString("%1/frame_sd_%2_%3.cache").arg(dir_path).arg(pic_mode->name).arg(series_suffix);
	}

	virtual void calculate()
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

class FilteredFrameSeriesMath : public FrameSeriesMath
{
	using FrameSeriesMath::FrameSeriesMath;
public:
	FilteredFrameSeriesMath(const QString& path, const QString& pattern, const PictStruct* mode, int percentile_) : FrameSeriesMath(path, pattern, mode), percentile(percentile_)
	{ };

	FilteredFrameSeriesMath(const QStringList& fnames, const PictStruct* mode, int percentile_) : FrameSeriesMath(fnames, mode), percentile(percentile_)
	{ };

protected:
	virtual QByteArray get_hash_key() const override
	{
		return CachingStorage::getFileListDTSHash(files, QString::number(percentile));
	}

	virtual void calculate() override
	{
		sd_frame.clear();
		avg_frame.clear();
		sd_frame.resize(pic_mode->n_pix);
		avg_frame.resize(pic_mode->n_pix);

		typedef NthPercentileFilter_v3<short> filter_t;
		typedef std::unique_ptr<filter_t> filter_ptr_t;

		const int total_frame_count = n_files() * pic_mode->kadr_count;
		if (total_frame_count <= 1)
			throw std::logic_error("Недостаточное число кадров!");


		const int n_frames_to_filter = total_frame_count * percentile / 100;
		const int excluded_frames = n_frames_to_filter * 2;
		const int frames_to_process = total_frame_count - excluded_frames;

		filter_ptr_t pixelFilter = std::make_unique<filter_t>(n_frames_to_filter, pic_mode->n_pix);
		{
			// Filter init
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
					//int end_pix_idx = min(pic_mode->n_pix, (stride_i + 1) * N_PIXELS_BATCH);
					//for (int i_pix = stride_i * N_PIXELS_BATCH; i_pix < end_pix_idx; ++i_pix)
						pixelFilter->observe(i_pix, p_subframe_data[i_pix]);
				}
			}

			// Sealing
			pixelFilter->seal();
		}

		// Processing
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
					auto pix_val_raw = p_subframe_data[i_pix];
					if (!pixelFilter->is_valid(i_pix, pix_val_raw))
						continue;
						
					double pix_val = static_cast<double>(pix_val_raw);
					
					avg_frame[i_pix] += pix_val;
					sd_frame[i_pix] += pix_val * pix_val;
				}
			}
		}

		for (int i_pix = 0; i_pix < pic_mode->n_pix; i_pix++)
		{
			avg_frame[i_pix] /= static_cast<double>(frames_to_process);
			sd_frame[i_pix] = std::sqrt(static_cast<double>(sd_frame[i_pix] - avg_frame[i_pix] * avg_frame[i_pix] * frames_to_process) / static_cast<double>(frames_to_process - 1));
		}

	}

	int percentile = 1;
};