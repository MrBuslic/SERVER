#pragma once

#include <algorithm>
#include <memory>
#include <cstdint>


template<typename value_type_>
class fixed_max_filter
{
public:
	typedef value_type_ value_type;

	fixed_max_filter(uint32_t sample_size_, uint32_t n_samples_) :
		sample_size(sample_size_), n_samples(n_samples_), min_values(std::make_unique<value_type[]>(n_samples_))
	{
		storage = std::unique_ptr<value_type[]>(new value_type[sample_size * n_samples]);
		std::fill(&min_values[0], &min_values[n_samples], (std::numeric_limits<value_type>::min)());
		std::fill(sample_ptr(0), sample_ptr(n_samples), (std::numeric_limits<value_type>::min)());
	}

	fixed_max_filter(const fixed_max_filter&) = delete;

	inline value_type& get_min(const uint32_t iSample)
	{
		return min_values[iSample];
	}

	inline value_type* sample_ptr(const uint32_t iSample) const
	{
		return &storage[iSample * sample_size];
	}

	void observe(const uint32_t iSample, const value_type& v)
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
			*p.first = (std::numeric_limits<value_type>::min)();
			seal(iSample);

			return false;
		}

		return true;
	}

protected:
	std::unique_ptr<value_type[]> storage;
	std::unique_ptr<value_type[]> min_values;
	uint32_t sample_size, n_samples;
};


template<typename value_type_>
class fixed_min_filter
{
public:
	typedef value_type_ value_type;

	fixed_min_filter(uint32_t sample_size_, uint32_t n_samples_) :
		sample_size(sample_size_), n_samples(n_samples_), max_values(std::make_unique<value_type[]>(n_samples_))
	{
		storage = std::unique_ptr<value_type[]>(new value_type[sample_size * n_samples]);
		std::fill(&max_values[0], &max_values[n_samples], (std::numeric_limits<value_type>::max)());
		std::fill(sample_ptr(0), sample_ptr(n_samples), (std::numeric_limits<value_type>::max)());
	}

	fixed_min_filter(const fixed_min_filter&) = delete;

	inline value_type& get_max(const uint32_t iSample)
	{
		return max_values[iSample];
	}

	inline value_type* sample_ptr(const uint32_t iSample) const
	{
		return &storage[iSample * sample_size];
	}

	void observe(const uint32_t iSample, const value_type& v)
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
			*p.first = (std::numeric_limits<value_type>::max)();
			seal(iSample);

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
class NthPercentileFilter
{
public:
	typedef element_type_ element_type;

	NthPercentileFilter(uint32_t sample_size, uint32_t n_samples) : 
		maxQ{ max_queue_t{ sample_size, n_samples } }, minQ{ min_queue_t{ sample_size, n_samples } } {};
	NthPercentileFilter(const NthPercentileFilter&) = delete;

	void observe(uint32_t iSample, const element_type& value)
	{
		maxQ.observe(iSample, value);
		minQ.observe(iSample, value);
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
	typedef fixed_max_filter<element_type> max_queue_t;
	typedef fixed_min_filter<element_type> min_queue_t;
	max_queue_t maxQ;
	min_queue_t minQ;
};

