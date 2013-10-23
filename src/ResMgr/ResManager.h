#pragma once

#include <windows.h>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

class ResourceLoader
{
public:
  ResourceLoader(HMODULE hMod = NULL);

  void* GetResourcePtr(LPCTSTR Resource, LPCTSTR section);
  int GetResourceSize(LPCTSTR Resource, LPCTSTR section);

protected:
  HGLOBAL GetResource(LPCTSTR Resource, LPCTSTR section);

  HMODULE m_hModule;
};
