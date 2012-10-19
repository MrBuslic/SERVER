#ifndef PROPS_HPP
#define PROPS_HPP

Q_PROPERTY(int SCH_LKA05_MU_O READ get_SCH_LKA05_MU_O)
int get_SCH_LKA05_MU_O()
{
	int res = 0;
	CHTENIE_SCHETCHIKA("СЧ_ЛКА05_МУ_О", res);
	return res;
}

#endif