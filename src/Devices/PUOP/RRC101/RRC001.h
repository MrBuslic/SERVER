#pragma once

#include <assert.h>
#include <cstdlib>
#include <cstring>

#ifdef _DEBUG
#include <exception>
#define Ensure(a) if (!(a)) throw std::exception("Wrong format of RRC result string ") //assert(a)
#else
#define Ensure(a) 
#endif

enum RRC001_Freq
{
	Freq_Undef = 0,
	Freq_10MHz = '0',
	Freq_5MHz = '1',
	Freq_10_24MHz = '2',
	Freq_2_048MHz = '3',
	Freq_1MHz = '4'
};

/*!
 * \brief
 * Полученный от компаратора результат измерения
 * 
 */
struct RRC001Result
{
	static const int RAWSTRING_LENGTH = 23;

	RRC001_Freq  m_iFreqMode;
	int          m_iDAC1, m_iDAC2;
	double		 m_Freq;

	RRC001Result() : m_iFreqMode(Freq_Undef), m_iDAC1(0), m_iDAC2(0), m_Freq(0) { };

	RRC001Result(const char* measure)
	{
		char fmtBuf[128];

		//Ensure(strlen(measure) == 23);
		Ensure(measure[0] == '[');
		Ensure(measure[2] == ' ');
		Ensure(measure[12] == ' ');
		Ensure(measure[17] == ' ');
		Ensure(measure[22] == ']');

		m_iFreqMode = Freq_Undef;
		switch(measure[1])
		{
		case '0':
			m_iFreqMode = Freq_10MHz;
			break;
		case '1':
			m_iFreqMode = Freq_5MHz;
			break;
		case '2':
			m_iFreqMode = Freq_10_24MHz;
			break;
		case '3':
			m_iFreqMode = Freq_2_048MHz;
			break;
		case '4':
			m_iFreqMode = Freq_1MHz;
			break;
		default:
			;
		};
		Ensure(m_iFreqMode != Freq_Undef);

		int mult = 0;
		switch(measure[3])
		{
		case '+':
		case ' ':
			mult = 1;
			break;
		case '-':
			mult = -1;
			break;
		default:
			;
		};
		Ensure(mult != 0);

		memcpy(fmtBuf, &measure[4], 8);
		fmtBuf[8] = '\0';
		int rawFreq = atoi(fmtBuf);
		m_Freq = mult * rawFreq * 1e-13;

		memcpy(fmtBuf, &measure[13], 4);
		fmtBuf[4] = '\0';
		m_iDAC1 = atoi(fmtBuf);

		memcpy(fmtBuf, &measure[18], 4);
		fmtBuf[4] = '\0';
		m_iDAC2 = atoi(fmtBuf);
	};
};

static bool TestRRC001Measure()
{
	double accuracy = 1e-13;
	RRC001Result test("[0 -12345678 2222 3333]");
	return ((test.m_iDAC1 == 2222) &&
		(test.m_iDAC2 == 3333) &&
		((test.m_Freq - (-12345678e-13)) < accuracy) &&
		(test.m_iFreqMode == Freq_10MHz)
		);
};