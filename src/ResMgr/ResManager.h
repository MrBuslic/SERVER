/**
*\file ResManager.h
* мнеджер ресурсов
*/

#pragma once

#include <windows.h>

/**
* \class ResourceLoader
* Загрузчик ресурсов.
*
*/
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
