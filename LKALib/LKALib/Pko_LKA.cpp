#include "Pko_LKA.h"

#include "Pko.h"

int CPkoLKA::WriteA32(const char* imagePath)
{
	 return pImpl->WriteA32(imagePath);
}

void CPkoLKA::SetLogProc(CPkoLKA::tpLogProc proc)
{
    pImpl->SetLogProc(proc);
}

CPkoLKA::Ptr CPkoLKA::GetNewInstance()
{
    return Ptr(new CPkoLKA());
}

CPkoLKA::CPkoLKA()
{
    pImpl = new CPkoImpl();
};

CPkoLKA::~CPkoLKA()
{
    delete pImpl;
}

bool CPkoLKA::switchVM(int vmId)
{
    return pImpl->switchVM(vmId);
}

bool	CPkoLKA::pkoInitPko(const char* comName, int dw, bool doRegReset)
{
    return pImpl->pkoInitPko(comName, dw, doRegReset);
};

void	CPkoLKA::pkoDeinitPko()
{
    return pImpl->pkoDeinitPko();
};

void	CPkoLKA::pkoClearBuffer()
{
    return pImpl->pkoClearBuffer();
};

int		CPkoLKA::pkoONCE(bool on)
{
    return pImpl->pkoONCE(on);
};

int   CPkoLKA::pkoWatchDog(bool state)
{
    return pImpl->pkoWatchDog(state);
}

int		CPkoLKA::pkoGetPAR(unsigned char* par)
{
    return pImpl->pkoGetPAR(par);
};  

int		CPkoLKA::pkoReadByte(unsigned long adr, unsigned char &b)
{
    return pImpl->pkoReadByte(adr, b);
};

int		CPkoLKA::pkoWriteByte(unsigned long adr, unsigned char b)
{
    return pImpl->pkoWriteByte(adr, b);
};

int		CPkoLKA::pkoReadWord(unsigned long adr, unsigned short &w) 
{
    return pImpl->pkoReadWord(adr, w);
};

int		CPkoLKA::pkoWriteWord(unsigned long adr, unsigned short w)
{
    return pImpl->pkoWriteWord(adr, w);
};

int		CPkoLKA::pkoReadDWord(unsigned long adr, unsigned long &dw)
{
    return pImpl->pkoReadDWord(adr, dw);
};

int		CPkoLKA::pkoWriteDWord(unsigned long adr, unsigned long dw)
{
    return pImpl->pkoWriteDWord(adr, dw);
};

int		CPkoLKA::pkoWriteReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoWriteReg(regAdr, byteCnt, pBuf);
};

int		CPkoLKA::pkoReadReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoReadReg(regAdr, byteCnt, pBuf);
};

int		CPkoLKA::pkoWriteData(unsigned long adr,int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoWriteData(adr, byteCnt, pBuf);
};

int		CPkoLKA::pkoReadData(unsigned long adr,int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoReadData(adr, byteCnt, pBuf);
};

int		CPkoLKA::pkoFillData(unsigned long adr,int byteCnt,unsigned char ch)
{
    return pImpl->pkoFillData(adr, byteCnt, ch);
};


unsigned int	CPkoLKA::pkoGetRAcCh()
{
    return pImpl->pkoGetRAcCh();
};


int		CPkoLKA::pkoWriteCom(int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoWriteCom(byteCnt, pBuf);
};

int		CPkoLKA::pkoReadCom(int byteCnt,unsigned char *pBuf)
{
    return pImpl->pkoWriteCom(byteCnt, pBuf);
};

unsigned long CPkoLKA::s2f(unsigned long sadr)
{
    return pImpl->s2f(sadr);
}

unsigned long CPkoLKA::f2s(unsigned long fadr)
{
    return pImpl->f2s(fadr);
}


