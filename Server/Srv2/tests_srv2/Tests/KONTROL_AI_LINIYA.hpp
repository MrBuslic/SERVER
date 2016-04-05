/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_LINIYA
 * Входные данные:
 *	ЛИНИЯ – строка, мнемоника линии, на которой ожидался сигнал
 * Допустимые значения: О, Р
 * НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд
 * Подаём на вход пустой массив
 * Ожидаемый результат: ARGUMENT_ERROR
 */

TEST(KONTROL_AI_LINIYA,	DISABLED_test1)
{
	MAplication_test app;
	EXPECT_EQ(ARGUMENT_ERROR, app.run_KONTROL_AI_LINIYA_impl("0", QVariantList()));
}

/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_LINIYA
 * Входные данные:
 *	ЛИНИЯ – строка, мнемоника линии, на которой ожидался сигнал
 * Допустимые значения: О, Р
 * НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд
 * Подаём на вход массив "12345" 
 * Ожидаемый результат: LOGIC_ERROR
 */

TEST(KONTROL_AI_LINIYA,	DISABLED_test2)
{
	MAplication_test app;
	EXPECT_EQ(LOGIC_ERROR, app.run_KONTROL_AI_LINIYA_impl("0", QVariantList() << 1 << 2 << 3 << 4 << 5));
}

/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_LINIYA
 * Входные данные:
 *	ЛИНИЯ – строка, мнемоника линии, на которой ожидался сигнал
 * Допустимые значения: О, Р
 * НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд
 * Подаём на вход массив "1001" 
 * Ожидаемый результат: SUCCESS
 */

TEST(KONTROL_AI_LINIYA,	test3)
{
	MAplication_test app;
	STUFFModule_mock* stf = app.addModule<STUFFModule_mock>(false);
	EXPECT_CALL(*stf, MVKU_Poll()).WillOnce(Return(true));
	ADSModule_mock* ads_mod = app.addModule<ADSModule_mock>();
	boost::shared_ptr<ADSModuleDevice_mock> ads_dev = ads_mod->AddDevice<ADSModuleDevice_mock>("ADS1","1");
	
	MN8Module_mock* mn_mod = app.addModule<MN8Module_mock>();
	boost::shared_ptr<MN8ModuleDevice_mock> mn_dev = mn_mod->AddDevice<MN8ModuleDevice_mock>("ADS1","1");

	EXPECT_CALL(*ads_mod, switch_to_device(2)).WillOnce(Return(1));


	
	
	EXPECT_EQ(LOGIC_ERROR, app.run_KONTROL_AI_LINIYA_impl("0", QVariantList() << 1001));
}