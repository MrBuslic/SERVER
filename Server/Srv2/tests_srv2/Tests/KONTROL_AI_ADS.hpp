/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_ADS
 * Входные данные:
 *	НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд.
 * Подаём на вход пустой массив
 * Ожидаемый результат: ARGUMENT_ERROR
 */

TEST(KONTROL_AI_ADS, DISABLED_test1)
{
	MAplication_test app;
	EXPECT_EQ(ARGUMENT_ERROR, app.run_KONTROL_AI_ADS_impl(QVariantList()));
}

/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_ADS
 * Входные данные:
 *	НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд.
 * Подаём на вход 1 - не существующую команду
 * Ожидаемый результат: LOGIC_ERROR
 */
TEST(KONTROL_AI_ADS, DISABLED_test2)
{
	MAplication_test app;
	EXPECT_EQ(LOGIC_ERROR, app.run_KONTROL_AI_ADS_impl(QVariantList() << 1));
}

/*
 * Название теста
 * Проверка входных параметров оператора KONTROL_AI_ADS
 * Входные данные:
 *	НОМЕР1 – целое, до четырех условных номеров АИ контролируемых команд.
 * Подаём на вход 1001 - существующую команду
 * Ожидаемый результат: SUCCESS
 */
TEST(KONTROL_AI_ADS, DISABLED_test3)
{
	MAplication_test app;
	STUFFModule_mock *stf = app.addModule<STUFFModule_mock>(false);
	EXPECT_CALL(*stf, MVKU_Poll()).WillOnce(Return(true));
	EXPECT_EQ(SUCCESS, app.run_KONTROL_AI_ADS_impl(QVariantList() << 1001));
}