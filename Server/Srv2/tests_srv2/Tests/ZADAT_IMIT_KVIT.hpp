/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_KVIT		
 * Входные данные:
 * ИМЯ - строка, имя квитанции, должна содержать ДА_СЧЗК, НЕТ_СЧЗК, ДА_КПИ или НЕТ_КПИ
 * Подаём на вход строку, содержащую "q"
 * Ожидаемый результат: invalid_argument
 */
TEST(ZADAT_IMIT_KVIT, DISABLED_test1)
{
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	EXPECT_THROW(app.run_ZADAT_IMIT_KVIT_impl("q"), std::invalid_argument); //std::invalid_argument LOGIC_ERROR
}

/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_KVIT		
 * Входные данные:
 * ИМЯ - строка, имя квитанции, должна содержать ДА_СЧЗК, НЕТ_СЧЗК, ДА_КПИ или НЕТ_КПИ
 * Подаём на вход строку, содержащую "q"
 * Ожидаемый результат: SUCCESS
 */
TEST(ZADAT_IMIT_KVIT, DISABLED_test2)
{
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	EXPECT_CALL(*frm, set_kvit(0, 2));
	EXPECT_EQ(SUCCESS, app.run_ZADAT_IMIT_KVIT_impl("ДА_СЧЗК")); 
}