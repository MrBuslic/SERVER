#ifndef CBKNPKLISTENER_HPP
#define CBKNPKLISTENER_HPP

#include "CrcUnit.h"
#include "BaseListener.h"
#include <QVector>

class TpoDataException : public std::exception
{
public:
	TpoDataException(const char* _what) : std::exception(_what) {};
};

class NPKDataReciever : public MonitorListenerInterface
{
public:
	class Wiper
	{
	public:
		Wiper(NPKDataReciever* dr) : _dr(dr){}
		~Wiper();
	private:
		NPKDataReciever* _dr;
	};
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }
	Wiper* ClearOnExit()
	{
		return new Wiper(this);
	}
	NPKDataReciever() : active(false) {};
	const unsigned short* get_data(int& size) const;
	bool IsActive() const { return active; }
	void SetActive(bool val) { active = val; }
private:
	bool active;
	QVector<unsigned short> data;
};

class NPKVerifyer : public MonitorListenerInterface
{
public:
	NPKVerifyer(NPKDataReciever* rec) : MonitorListenerInterface(), _rec(rec)
	{	}

	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

protected:
	const unsigned short* get_data(int& size) const
	{
		return _rec->get_data(size);
	}

private:
	NPKDataReciever* _rec;
};

class TPOAnswerListener : public MonitorListenerInterface
{
public:
	TPOAnswerListener() : active(false) {};

	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

	bool IsActive() const { return active; }
	void SetActive(bool val) { active = val; }
private:
	bool active;
};

class CBKNPKVerifyer : public NPKVerifyer
{
public:
	CBKNPKVerifyer(NPKDataReciever* rec);
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

private:
	QVariantList awaited_oks;
};


#endif