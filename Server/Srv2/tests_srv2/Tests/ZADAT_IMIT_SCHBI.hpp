//QString. QVariant = QString. Operator(QVariant.toList());
/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_SCHBI
 * Входные данные:
 * СЧБИ1 – целое, тридцатидвухразрядное слово
 * Подаём на вход массив QVariant
 * Ожидаемый результат: SUCCESS
 */
 
 TEST(ZADAT_IMIT_SCHBI, DISABLED_test1)
 {
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	EXPECT_EQ(SUCCESS, app.run_ZADAT_IMIT_SCHBI_impl(QVariantList() << 1 << 2 << 3 << 4));
}

/*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_SCHBI
 * Входные данные:
 * СЧБИ1 – целое, тридцатидвухразрядное слово
 * Подаём на вход массив QVariant.toList(), приравненного к QString.
 * Ожидаемый результат: эксепшн
 */
 
 TEST(ZADAT_IMIT_SCHBI, DISABLED_stest2)
 {
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	QString str = "qwe";
	QVariant var = str;
	EXPECT_THROW(app.run_ZADAT_IMIT_SCHBI_impl(var.toList()), std::invalid_argument);
 }

 /*
 * Название теста
 * Проверка входных параметров оператора ZADAT_IMIT_SCHBI
 * Входные данные:
 * СЧБИ1 – целое, тридцатидвухразрядное слово
 * Подаём на вход массив QVariant.toList(), приравненного к QString.
 * Ожидаемый результат: SUCCESS. Что бы убедиться, что тест проходит, несмотря на неверность входного параметра
 */
 
 TEST(ZADAT_IMIT_SCHBI, DISABLED_test3)
 {
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	QString str = "qwe";
	QVariant var = str;
	EXPECT_EQ(SUCCESS, app.run_ZADAT_IMIT_SCHBI_impl(var.toList()));
 }