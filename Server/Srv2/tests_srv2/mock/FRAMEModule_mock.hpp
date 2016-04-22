class FRAMEModule_mock : public FRAMEModule
{
public:
	MOCK_METHOD0(is_running, bool());
	MOCK_METHOD0(clear_kvit, void());
	MOCK_METHOD2(set_kvit, void(int kvit, int line_num));
	MOCK_METHOD1(set_schbi, void(QVariantList SCHBI));
};
