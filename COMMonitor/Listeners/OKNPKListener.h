#ifndef OKNPKLISTENERS_HPP
#define OKNPKLISTENERS_HPP

#include "MonitorListener.h"
#include "CBKNPKListener.h"

class OKNPKVerifyer : public NPKVerifyer
{
public:
	OKNPKVerifyer(NPKDataReciever* rec) 
		: NPKVerifyer(rec) { }

	void UpdateOKList(const QVariantList& oksToAdd, const QVariantList& oksToRemove);

	void Commit(const OMNI_msg& mko_msg) override;
private:
	QVariantList awaited_oks;
};


#endif
