#ifndef OKNPKLISTENERS_HPP
#define OKNPKLISTENERS_HPP

#include "CBKNPK.h"

class OKNPKVerifyer : public NPKVerifyer
{
public:
	OKNPKVerifyer(NPKDataReciever* rec) 
		: NPKVerifyer(rec) { }

	void UpdateOKList(const QVariantList& oksToAdd, const QVariantList& oksToRemove);

	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsActive() const { return active; }
	void SetActive(bool val) { active = val; }
private:
	bool active;
	QVariantList awaited_oks;
};


#endif
