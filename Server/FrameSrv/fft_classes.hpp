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
