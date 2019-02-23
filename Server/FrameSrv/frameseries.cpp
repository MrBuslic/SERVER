	#include "frameseries.h"
#include "percentile.hpp"

#include <easy_frame_io.h>
#include <CadrInfo.h>

#include <algorithm>
#include <memory>
#include <cstdint>

#include <QDataStream>
#include <QDir>
#include <QMessageAuthenticationCode>
#include <QDateTime>


 

//////////////////////////////////////////////////////////////////////////

FrameSeriesMath::FrameSeriesMath(const QString& path, const QString& pattern, const PictStruct* mode) 
	: pic_mode(mode), series_suffix("all"), src_path(path)
{
	QDir vx_dir(path);
	QString in_path = vx_dir.absolutePath() + "/";
	files = vx_dir.entryList(QStringList() << pattern, QDir::NoDotAndDotDot | QDir::Files, QDir::Type | QDir::Name | QDir::IgnoreCase);
	if (files.empty())
		return;

	for (QString& fn : files)
		fn.prepend(in_path);

	//process();
}

FrameSeriesMath::FrameSeriesMath(const QStringList& fnames, const PictStruct* mode) : pic_mode(mode)
{
	files = fnames;
	if (files.empty())
		return;

	// TODO: use better hash
	QString crc_key_str = files.join(QChar(';'));
	QByteArray crc_key_bytes = crc_key_str.toLocal8Bit();
	quint16 crc = qChecksum(crc_key_bytes.data(), crc_key_bytes.length());
	series_suffix = QString::number(crc, 16);

	src_path = QFileInfo(files[0]).absoluteDir().absolutePath() + "/";
	
	//process();
}

void FrameSeriesMath::process()
{
	init_cache_fns();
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

void FrameSeriesMath::init_cache_fns()
{
	avg_cache_fn = QString("%1/frame_avg_%2_%3.cache").arg(src_path).arg(pic_mode->name).arg(series_suffix);
	sd_cache_fn = QString("%1/frame_sd_%2_%3.cache").arg(src_path).arg(pic_mode->name).arg(series_suffix);
}

void FrameSeriesMath::calculate()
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

			for (uint32_t i_pix = 0; i_pix < pic_mode->n_pix; ++i_pix)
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

	for (uint32_t i_pix = 0; i_pix < pic_mode->n_pix; i_pix++)
	{
		avg_frame[i_pix] /= static_cast<double>(total_frame_count);
		sd_frame[i_pix] = std::sqrt(static_cast<double>(sd_frame[i_pix] - avg_frame[i_pix] * avg_frame[i_pix] * total_frame_count) / static_cast<double>(total_frame_count - 1));
	}
}

bool FrameSeriesMath::load()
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

bool FrameSeriesMath::save()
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

QByteArray FrameSeriesMath::get_hash_key() const
{
	return CachingStorage::getFileListDTSHash(files);
}

QByteArray FilteredFrameSeriesMath::get_hash_key() const
{
	return CachingStorage::getFileListDTSHash(files, QString::number(percentile));
}

void FilteredFrameSeriesMath::init_cache_fns()
{
	avg_cache_fn = QString("%1/frame_avg_flt%2_%3_%4.cache").arg(src_path).arg(percentile).arg(pic_mode->name).arg(series_suffix);
	sd_cache_fn = QString("%1/frame_sd_flt%2_%3_%4.cache").arg(src_path).arg(percentile).arg(pic_mode->name).arg(series_suffix);
}

void FilteredFrameSeriesMath::calculate()
{
	sd_frame.clear();
	avg_frame.clear();
	sd_frame.resize(pic_mode->n_pix);
	avg_frame.resize(pic_mode->n_pix);

	typedef NthPercentileFilter<Q10File::DataElement> filter_t;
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

				for (uint32_t i_pix = 0; i_pix < pic_mode->n_pix; ++i_pix)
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

			for (uint32_t i_pix = 0; i_pix < pic_mode->n_pix; ++i_pix)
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

	for (uint32_t i_pix = 0; i_pix < pic_mode->n_pix; i_pix++)
	{
		avg_frame[i_pix] /= static_cast<double>(frames_to_process);
		sd_frame[i_pix] = std::sqrt(static_cast<double>(sd_frame[i_pix] - avg_frame[i_pix] * avg_frame[i_pix] * frames_to_process) / static_cast<double>(frames_to_process - 1));
	}
}

//////////////////////////////////////////////////////////////////////////

CachingStorage::CachingStorage(const QString& fname, const QByteArray& key) :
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

CachingStorage::~CachingStorage()
{
	if (file.isOpen())
		file.close();

	if (!touched)
		file.remove();
}

bool CachingStorage::isReadable() const
{
	return can_read;
}

bool CachingStorage::isWriteable() const
{
	return can_write;
}

void CachingStorage::invalidate()
{
	remove();
	prepareForWrite();
}

void CachingStorage::remove()
{
	can_read = false;
	can_write = false;
	if (file.isOpen())
		file.close();

	file.remove();
}

QDataStream& CachingStorage::getStream()
{
	touched = true;
	return data_stream;
}

QByteArray CachingStorage::getFileListDTSHash(const QStringList& fnames, const QString& extra_key /*= ""*/)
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

QByteArray CachingStorage::getFileContents(const QString& fname)
{
	QFile in_file(fname);

	if (!in_file.open(QIODevice::ReadOnly))
		throw std::exception("Ошибка открытия файла!");

	QByteArray ret = in_file.readAll();
	in_file.close();

	return ret;
}

void CachingStorage::prepareForWrite()
{
	can_write = file.open(QIODevice::WriteOnly);
	if (!can_write)
		return;

	data_stream.setDevice(nullptr);
	data_stream.setDevice(&file);
	data_stream << cache_key;
}
