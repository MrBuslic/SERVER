/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_INF_CBK
 * Входные данные:
 * ЭТАЛОН1 – целое, массив из 32-х 16-разрядных слов
 * Подаём на вход массив из 3-х слов
 * Ожидаемый результат: ARGUMENT_ERROR
 */
TEST(ZADAT_IMIT_SP, DISABLED_test1)
{
	MAplication_test app;
	EXPECT_EQ(ARGUMENT_ERROR, app.run_ZADAT_IMIT_SP_impl(QVariantList() << 0 << 1 << 2 ));
}

/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_INF_CBK
 * Входные данные:
 * ЭТАЛОН1 – целое, массив из 32-х 16-разрядных слов
 * Подаём на вход массив из 32-ти слов
 * Ожидаемый результат: LOGIC_ERROR, т.к. проверяются лишь входные параметры
 */
TEST(ZADAT_IMIT_SP, DISABLED_test2)
{
	MAplication_test app;
	EXPECT_EQ( LOGIC_ERROR, app.run_ZADAT_IMIT_SP_impl(QVariantList() << 0 << 1 << 2 << 3 << 4 << 5 <<
		6 << 7 << 8 << 9 << 10 << 11 << 12 << 13 << 14 << 15 << 16 << 17 << 18 << 19 << 20 << 21 << 22 << 
		23 << 24 << 25 << 26 << 27 << 28 << 29 << 30 << 31));
}