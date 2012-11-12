// lka_test.cpp: определяет точку входа для консольного приложения.
//

#include "stdafx.h"
#include <conio.h>
#include <iostream>

#include <locale>
#include <Windows.h>

#include <boost/program_options/parsers.hpp>
#include <boost/program_options/variables_map.hpp>
namespace bpo = boost::program_options;

#include "RomOp.h"

void LogProc(const char* str)
{
    //printf("%s\n", str);
  printf("%s", str);
}


class LkaWriter
{
public:
	LkaWriter(int argc, _TCHAR* argv[])
	{
		//lka = CPkoLKA2::GetNewInstance();
		lka = new CPkoLKA2();
		lka->SetLogProc(&LogProc);
		configValid = parseArgs(argc, argv);
	}

	~LkaWriter()
	{
		delete lka;
	}

	int Process()
	{
		if (!configValid)
			return -1;
		try
		{
			lka->pkoInitPko(port.c_str(), 0xFF, true);

			auto task = RomTask(lka, config);
			task.Perform(static_cast<RomTask::LkaVM>(vm_mask));

		}
		catch (const std::exception& e)
		{
			std::cout << "!!!!!!! EXCEPTION: " << e.what() << std::endl; 
			return 1;
		}
		lka->pkoDeinitPko();
		return 0;
	};
protected:
	bool parseArgs(int argc, _TCHAR* argv[])
	{
		bpo::options_description desc;
		desc.add_options()
			("cfg", bpo::value<std::string>(), "Путь до файла config")
			("vxiaddr", bpo::value<std::string>(), "Адрес мезонина на шине VXI (VXIx::xx::INSTR)")
			("vmmask", bpo::value<int>()->default_value(0), "vm mask")
			;

		bpo::variables_map vm;
		bpo::wcommand_line_parser wlp(argc, argv);
		wlp.options(desc);
		try
		{
			bpo::store(wlp.run(), vm);
			bpo::notify(vm);

			if (vm["cfg"].empty() || vm["vxiaddr"].empty())
				throw std::invalid_argument("Error");
			config = vm["cfg"].as<std::string>();
			port = vm["vxiaddr"].as<std::string>();

			vm_mask = vm["vmmask"].as<int>();
		}
		catch(...) //boost::bad_any_cast
		{
			//std::cout << "Argument parsing failed!" << std::endl;
			std::cout << "Использование: " << argv[0] << " [опции] runmode vxiaddr rompath" << std::endl;
			desc.print(std::cout);
			return false;
		}
		printf("Cfg: %s, port %s, vm %x\n", config.c_str(), port.c_str(), vm_mask);
		return true;
	}

	//CPkoLKA2::Ptr lka;
	CPkoLKA2* lka;
	std::string port, config;
	int vm_mask;

	bool configValid;
};


int _tmain(int argc, _TCHAR* argv[])
{
  std::locale::global(std::locale(""));
	LkaWriter writer(argc, argv);
	return writer.Process();
}