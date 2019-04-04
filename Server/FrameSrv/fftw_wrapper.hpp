#pragma once

#include <ccomplex>
#include <fftw3.h>

#include <memory>
#include <algorithm>
#include <cstdint>

namespace fftw
{
	typedef fftw_complex complex;
	typedef std::complex<double> stdcomplex;

	class Value_array
	{
	public:
		Value_array(int32_t dim) : _size(dim)
		{
			_ptr = reinterpret_cast<complex*>(fftw_malloc(sizeof(complex)* dim));
		}

		~Value_array()
		{
			fftw_free(_ptr);
		}

		int32_t size() const
		{
			return _size;
		}

		//fftw_complex* operator[] (uint32_t idx)
		//{
		//	return &_ptr[idx];
		//}

		operator complex*()
		{
			return _ptr;
		}

		void reset()
		{
			memset(_ptr, 0, _size * sizeof(_size));
		}

		//explicit operator std::complex<double>*()
		std::complex<double>* as_std()
		{
			return reinterpret_cast<stdcomplex*>(_ptr);
		}

		void normalize()
		{
			std::for_each(_ptr, _ptr + _size, [&](complex& _val){
				stdcomplex* val = reinterpret_cast<stdcomplex*>(&_val);
				*val /= _size;
			});
		}

	private:
		complex* _ptr;
		int32_t _size;
	};

	class Plan_1d
	{
		fftw_plan _plan;
	public:
		Plan_1d(int32_t dim, Value_array& in, Value_array& out, int32_t dft_sign, uint32_t planner_mode)
		{
			_plan = fftw_plan_dft_1d(dim, in, out, dft_sign, planner_mode);
		}

		~Plan_1d()
		{
			fftw_destroy_plan(_plan);
		}

		void execute()
		{
			fftw_execute(_plan);
		}
	};

	class Wisdom
	{
	public:
		static void forget()
		{
			fftw_forget_wisdom();
		}

		static bool save_to_filename(const char* fname)
		{
			return (fftw_export_wisdom_to_filename(fname) != 0);
		}

		static bool load_from_filename(const char* fname)
		{
			return (fftw_import_wisdom_from_filename(fname) != 0);
		}
	};

	class Threading
	{
	public:
		static bool init()
		{
			return (fftw_init_threads() != 0);
			return false;
		}

		static void deinit()
		{
			fftw_cleanup_threads();
		}

		static void use_nthreads(int nthreads)
		{
			fftw_plan_with_nthreads(nthreads);
		}

		static void timelimit(double _time)
		{
			fftw_set_timelimit(_time);
		}

		class ThreadingCleanupManager
		{
		public:
			ThreadingCleanupManager()
			{
				Threading::init();
			}

			~ThreadingCleanupManager()
			{
				Threading::deinit();
			}
		};
	};
}
