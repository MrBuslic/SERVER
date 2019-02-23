#pragma once

#include <memory>
#include <cstdint>
#include <QVector>
#include <QByteArray>
#include <QString>
#include <QStringList>
#include <QFile>
#include <QDataStream>

class IFrameSeriesMath
{
public:
	typedef QVector<double> FrameData;

	virtual ~IFrameSeriesMath() {};
	virtual FrameData get_sd() = 0;
	virtual FrameData get_avg() = 0;
	virtual void process() = 0;
	virtual int32_t n_files() const = 0;

protected:
	virtual void init_cache_fns() = 0;
	virtual QByteArray get_hash_key() const = 0;
	virtual void calculate() = 0;
};

class PictStruct;

class CachingStorage
{
public:
	CachingStorage(const QString& fname, const QByteArray& key);
	~CachingStorage();
	bool isReadable() const;
	bool isWriteable() const;
	void invalidate();
	void remove();
	QDataStream& getStream();
	static QByteArray getFileListDTSHash(const QStringList& fnames, const QString& extra_key = "");
	static QByteArray getFileContents(const QString& fname);

protected:
	void prepareForWrite();

	bool can_read;
	bool can_write;
	bool touched;
	QString filename;
	QFile file;
	QByteArray cache_key;
	QDataStream data_stream;
};


class FrameSeriesMath : public IFrameSeriesMath
{
public:
	virtual ~FrameSeriesMath() {};
	FrameSeriesMath(const QString& path, const QString& pattern, const PictStruct* mode);
	FrameSeriesMath(const QStringList& fnames, const PictStruct* mode);

	int32_t n_files() const override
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

	void process() override;

protected:
	virtual QByteArray get_hash_key() const override;
	void init_cache_fns() override;
	virtual void calculate();
	bool load();
	bool save();

	QStringList files;
	QString series_suffix, src_path;
	FrameData sd_frame, avg_frame;
	std::unique_ptr<CachingStorage>	p_sd_cache, p_avg_cache;
	QString sd_cache_fn, avg_cache_fn;
	const PictStruct* pic_mode;
};

class FilteredFrameSeriesMath : public FrameSeriesMath
{
	using FrameSeriesMath::FrameSeriesMath;
public:
	FilteredFrameSeriesMath(const QString& path, const QString& pattern, const PictStruct* mode, int percentile_) : 
		FrameSeriesMath(path, pattern, mode), percentile(percentile_) { };

	FilteredFrameSeriesMath(const QStringList& fnames, const PictStruct* mode, int percentile_) : 
		FrameSeriesMath(fnames, mode), percentile(percentile_) { };

protected:
	virtual QByteArray get_hash_key() const override;
	void init_cache_fns() override;
	virtual void calculate() override;
	int percentile;
};