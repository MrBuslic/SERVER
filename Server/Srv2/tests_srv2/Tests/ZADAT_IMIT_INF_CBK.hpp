/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_INF_CBK
 * Входные данные
 * ИМЯ1 - целое, массив из 32-х 16-разрядных слов
 * Подаём на вход массив из 3-х слов
 * Ожидаемый результат: эксепшн
 */
TEST(ZADAT_IMIT_INF_CBK, DISABLED_test1)
{
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));

	EXPECT_THROW(app.run_ZADAT_IMIT_INF_CBK_impl(QVariantList() << 0 << 1 << 2), std::invalid_argument);
}