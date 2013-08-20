#include "Application.h"


int MApplication::REZHIM_PEREDACHI_KOMAND_impl(QString IMYA)
{
	KU_Mode = IMYA;
	return SUCCESS;
}
int MApplication::VYDAT_KU_impl(QString KOMANDA)
{
	int res = LOGIC_ERROR;
	if (KU_Mode == "ВЧ")
	{
		if (KOMANDA.contains("РКН"))
		{
			KPI_COMMANDS::iterator kpi_itr = kpi_commands.find(KOMANDA.toStdString());
			if (kpi_itr == kpi_commands.end())
				throw std::exception("Неизвестная команда");
			unsigned int tmp_KS = 0xE0000007;
			tmp_KS += QString(kpi_itr->second.get<4>()[0].c_str()).toInt(NULL, 16) << 3;
			tmp_KS += kpi_itr->second.get<3>() << 19; 
			tmp_KS += kpi_itr->second.get<2>() << 24; 

			emit emitRemoteCall("ВЫДАТЬ_КПИ_МЦА", QVariantList()
													<<0/*ВЧ*/
													<<1/*контроль донесения*/
													<<3/*РКН1*/
													<<1/*число слов*/
													<<1/*признак РКН*/
													<<0/*признак модификации*/
													<<QVariant(QVariantList()<<tmp_KS/*информация*/)
															, res);
		}
	}
	return res;
}
int MApplication::UST_BV_impl(QString BV)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int tmp_bv = QTime::fromString("00:00:00", "hh:mm:ss").secsTo(QTime::fromString(BV, "hh:mm:ss"));
	unsigned int tmp_KS = SK_UST_BV + ((tmp_bv/4) <<  7) + (PREFIX_SK << 30);
	omni_bu.send_SK(tmp_KS, QList<unsigned int>(), 0);
	return SUCCESS;
}
int MApplication::STOP_BV_impl()
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	omni_bu.send_command(BU_STOP);
	return SUCCESS;
}
int MApplication::PUSK_BV_impl()
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	omni_bu.send_command(BU_START);
	return SUCCESS;
}
int MApplication::ZAPM_impl(QString M, int NOMER, QVariantList SD1){return NOT_IMPLEMENTED;}
int MApplication::UEM_impl(QString M, int NOMER, int MASKA){return NOT_IMPLEMENTED;}
int MApplication::UNM_impl(QString M, int NOMER, int MASKA){return NOT_IMPLEMENTED;}
int MApplication::CHT_PZU_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	unsigned int tmp_KS = SK_CHT_PZU + (ADR << 7) + (PREFIX_SK << 30);
	omni_bu.send_SK(tmp_KS, QList<unsigned int>(), 32);
	IMYA_MASSIVA = (*omni_bu)->Data_Received();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< 32; i++)
		tmp_str += QString(" 0x%1").arg(IMYA_MASSIVA[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return SUCCESS;
}
int MApplication::CHT_OZU_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	unsigned int tmp_KS = SK_CHT_OZU + (ADR << 7) + (PREFIX_SK << 30);
	omni_bu.send_SK(tmp_KS, QList<unsigned int>(), 32);
	IMYA_MASSIVA = (*omni_bu)->Data_Received();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< 32; i++)
		tmp_str += QString(" 0x%1").arg(IMYA_MASSIVA[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return SUCCESS;
}
int MApplication::CHT_M_impl(QString M, int NOMER, int& SLOVO){return NOT_IMPLEMENTED;}
int MApplication::KUF4_impl(int ADR, int KOMANDA){return NOT_IMPLEMENTED;}
int MApplication::VS_MCA_impl(){return NOT_IMPLEMENTED;}
int MApplication::REALMIP_impl(){return NOT_IMPLEMENTED;}
int MApplication::ZAP_CHKU_impl(int NOMER_CHKU, int UPR_SLOVO){return NOT_IMPLEMENTED;}
int MApplication::UE_CHKU_impl(int NOMER_CHKU, int MASKA){return NOT_IMPLEMENTED;}
int MApplication::UN_CHKU_impl(int NOMER_CHKU, int MASKA){return NOT_IMPLEMENTED;}
int MApplication::ZAP_ABN_impl(int ADR, int PADR, int BAJT_DANNYX){return NOT_IMPLEMENTED;}
int MApplication::ZAP_CHIS_impl(int NOMER_CHIS, int INFORMACIYA){return NOT_IMPLEMENTED;}
int MApplication::ZAP_CHKO_impl(int NOMER_CHKO, int INFORMACIYA){return NOT_IMPLEMENTED;}
int MApplication::ZAP_CHKD_impl(int NOMER_CHKD, int CHISLO){return NOT_IMPLEMENTED;}
int MApplication::MIP_impl(int ADR_PPZU, QVariantList SLOVO1){return NOT_IMPLEMENTED;}
int MApplication::ZAP_CHMP_impl(int NOMER_CHMP, QVariantList SLOVO1){return NOT_IMPLEMENTED;}
int MApplication::UST_0_BV_impl(QString VREMYA_UTC){return NOT_IMPLEMENTED;}
int MApplication::UST_UTC_impl(QString VREMYA_UTC){return NOT_IMPLEMENTED;}
int MApplication::ISX_VV_VS_impl(){return NOT_IMPLEMENTED;}
int MApplication::CHTAB_impl(int ADR, int PADR, int CHISLO_SLOV){return NOT_IMPLEMENTED;}
int MApplication::ZAPAB_impl(int ADR, int PADR, QVariantList SLOVO1){return NOT_IMPLEMENTED;}
int MApplication::VK_ZAP_impl(QString NOM_KOM, QString BV){return NOT_IMPLEMENTED;}
int MApplication::VKO_ZAP_impl(QString NOM_KOM, QString BV){return NOT_IMPLEMENTED;}
int MApplication::VK_STIR_impl(QString NOM_KOM, QString BV){return NOT_IMPLEMENTED;}
int MApplication::VK_STIR_impl(int ADR){return NOT_IMPLEMENTED;}
int MApplication::VK_STIR_impl(QString NOM_KOM){return NOT_IMPLEMENTED;}
int MApplication::VK_STIR_VSE_impl(){return NOT_IMPLEMENTED;}
