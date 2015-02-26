//==============================================================//
//			 Объявления функций выдачи через ЦБК				//
//==============================================================//
	int PODKLYUCHIT_MPSH_impl_CVK(int KR, int MKO);
	int OTKLYUCHIT_MPSH_impl_CVK();
	int PODKLYUCHIT_MPR_impl_CVK(int KR, int MKO, int FK);
	int OTKLYUCHIT_MPR_impl_CVK();
	int VOJTI_SINXR_impl_CVK(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);
	int VYDAT_KPI_MCA_impl_CVK(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1);
	int REZHIM_PRIEMA_MCA_impl_CVK(int REZHIM);
	int ZAVERSHENIE_SEANSA_MPSH_impl_CVK();
	int ZADANIE_RAB_KA_impl_CVK(int KA, int SI);

//==============================================================//
//		 Объявления функций для синхронизации					//
//==============================================================//
	static DWORD SendKPI(PMSG_PUOP kpi, void* par);
	static DWORD EndSync(PMSG_PUOP kpi, void* par);
	static DWORD EndKpi(PMSG_PUOP kpi, void* par);
	static DWORD getKvitSCHZK(PMSG_PUOP schzk, void* par);
	static DWORD getSCHBK(PMSG_PUOP schbk, void* par);
	static DWORD getKvitKPI(PMSG_PUOP kpi, void* par);
	static DWORD sendIbepErrMSg(PMSG_PUOP kpi, void* par);
	static void kpiRes(int res);

//==============================================================//
//			 Объявления функций выдачи через ПУОП				//
//==============================================================//
	/*
	* \brief Функция получения квитанции ДА/НЕТ СЧЗК из кадра
	* возвращает: true  - квитанция "ДА СЧЗК"
	*			  false - квитанция "НЕТ СЧЗК"
	*/
	bool GetKvitSCHZK();

	/*
	* \brief Функция получения квитанции на выдачу КПИ из кадра
	* возвращает: true  - квитанция "ДА КПИ"
	*			  false - квитанция "НЕТ КПИ"
	*/
	bool GetKvitKPI();

	/// Функция получения СЧБК из кадра
	bool GetSCHBK();

	/*
	* \brief Функция получения квитанции ДА/НЕТ СЧЗК от МПР
	* возвращает: true  - квитанция "ДА СЧЗК"
	*			  false - квитанция "НЕТ СЧЗК"
	*/
	bool GetKvitSCHZK_MPR();

	/*
	* \brief Функция получения квитанции на выдачу КПИ от МПР
	* возвращает: true  - квитанция "ДА КПИ"
	*			  false - квитанция "НЕТ КПИ"
	*/
	bool GetKvitKPI_MPR();

	/// Функция получения СЧБК от МПР
	bool GetSCHBK_MPR();

	STRMPSHR shri;

	/// Функция чтения слова состояния 14Н736
	DWORD ReadWState();

	/// Установка ожидания ПУПСов
	void WaitPups();

	/// Снятие ожидания ПУПСов
	void StopWaitPups();

	/// Установка ожидания КПИ
	void WaitKPI();

	/// Снятие ожидания КПИ
	void StopWaitKPI();

	/// Установка ожидания СЧБК
	void WaitSCHBK();

	/// Снятие ожидания СЧБК
	void StopWaitSCHBK();

	/// Функция выдачи на радиолинию
	void SendRV(WORD * data);

	/// Функция выдачи сообщения по каналу МКО
	DWORD SendMsgMKO(BYTE adr, BYTE sadr, BYTE tr, BYTE count, WORD * w);

	/// Функция проверки слова состояния и отправки сообщения
	DWORD CheckStateAndSendMsg(WORD priznak, BYTE subadr, BYTE count);

	/// Функция зачистки битов слова состояния 14Н736
	DWORD ClearWState(WORD * w);

	/// Функция подсчета КС
	WORD GetKS(WORD CntW, WORD * wd);

	/// функция проверки КС
	bool CheckKS(WORD * wd, WORD Len, WORD * KS);

	/// Печать сообщения контроллера МКО
	void PrintMsgMKO2(int Err, BYTE adr, BYTE sadr, BYTE tr, BYTE count, WORD * w);

	/// слот получения ПУПСа
	//void slotWaitPUPS(int KS, int chan, QVariantList data);

	/// слот получения КПИ
	//void slotGetKPI(int KS, int chan, QVariantList data);

	/// слот получения СЧБК
	//void slotGetSCHBK(int KS, int chan, QVariantList data);

	/// Сравнение полученной КПИ и исходной
	DWORD CompareKPI();

	// шаги алготритма вхождения в синхронизацию
	DWORD SyncStep0(); /// Отправка запроса на синхронизацию
	DWORD SyncStep1(); /// Чтение синхропосылки
	DWORD SyncStep2(); /// Отправка синхропосылки
	DWORD SyncStep3(); /// Чтение состояния синхронизации
	DWORD SyncStep4(); /// СЧБК
	DWORD SyncStep5(); /// Чтение состояния СЧБК
	DWORD SyncStep6(); /// Чтение состояния завершения синхронизации

	// шаги алготритма выдачи КПИ
	DWORD KPIStep0();  /// Запрос на выдачу КПИ	
	DWORD KPIStep1();  /// Чтение ШКПИ 
	DWORD KPIStep2();  /// Выдача ШКПИ
	DWORD KPIStep3();  /// Чтение состояния передачи ШКПИ
	DWORD KPIStep4();  /// Чтение состояния преобразования КПИ

	/// событие получения ПУПСа
	void evWaitPUPS(int KS, int chan, QVariantList data);

	/// событие получения КПИ
	void evGetKPI(int KS, int chan, QVariantList data);

	/// событие получения СЧБК
	void evGetSCHBK(int KS, int chan, QVariantList data);

	
	
	///////////////////// Операторы для выдачи КПИ через ПУ
	/// подключение 14Н736
	int Init14H736(int KR, int MKO);

	/// подключение 14Н737
	int Init14H737(int KR, int MKO, int FK);

	/// отключение 14Н736
	int DeInit14H736();

	/// отключение 14Н737
	int DeInit14H737();

	int UST_SIGNAL_MPSH_MPR_PUOP(QString UST, int KR, QString SIGNAL);
	int SNYAT_SIGNAL_MPSH_MPR_PUOP(QString UST, QString KR, QString SIGNAL);
	int SCHIT_SOST_LINIJ_MPSH_MPR_PUOP(QString UST, QString KR);
	int VYDAT_KMD_MPSH_MPR_PUOP(int ADR, int PODADR, QString NAPR, QVariantList SD1);


	/*
	// войти в синхронизацию
	// параметры:
	//		КА - номер КА 
	//		KP - номер КП 
	//		SI - номер СИ 
	//		PK - режим 
	//		KD - признак необходимости контроля донесения на МКО
	//		NS - номер вхождения в синхронизацию( если 0,  то приращение текущего счетчика) 
	//		PKOI - признак комплекта КОИ (игнорируется)
	//		ККК - признак контроля квитанций в кадре 
	*/
	int VOJTI_SINXR_PUOP(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);

	/*
	* \brief выдать КПИ
	*	\param KANAL	- канал выдачи КПИ (не используется)
	*	\param KD		- признак необходимости контроля донесения 
	*	\param VI		- признак вида информации
	*	\param CHSKPI	- число слов КПИ
	*   \param RKN		- признак РКН
	*	\param PKPI2	- признак модификации КПИ2
	*	\param KPI1	- слова КПИ
	*/
	int VYDAT_KPI_MCA_PUOP(int KANAL, int KD, int VI, int CHSKPI, 
						   int RKN, int PKPI2, QVariantList KPI1);

	/// Функция "Режим приема МЦА"
	int REZHIM_PRIEMA_MCA_PUOP(int REZHIM);

	/// Функция "Задание на работу КА"
	int ZADANIE_RAB_KA_PUOP(int KA, int SI);
	
	/// Функция завершения сеанса связи
	DWORD EndSeanSv_PUOP();