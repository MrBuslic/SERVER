#include "ResManager.h"

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

ResourceLoader::ResourceLoader( HMODULE hMod /*= NULL*/ ) : m_hModule(hMod)
{
	if (hMod == NULL)
		m_hModule = (HMODULE)&__ImageBase;
}

void* ResourceLoader::GetResourcePtr( LPCTSTR Resource, LPCTSTR section )
{
	HGLOBAL glob = GetResource(Resource, section);
	if (glob == NULL)
	{
		return NULL;
	}
	return LockResource(glob);
}

int ResourceLoader::GetResourceSize( LPCTSTR Resource, LPCTSTR section )
{
	HRSRC res = FindResource(m_hModule, Resource, section); //MAKEINTRESOURCE(ResourceID)
	if (res == NULL)
	{
		return -1;
	}
	return SizeofResource(m_hModule, res);
}

HGLOBAL ResourceLoader::GetResource( LPCTSTR Resource, LPCTSTR section )
{
	HRSRC res = FindResource(m_hModule, Resource, section);
	if (res == NULL)
	{
		return NULL;
	}
	return LoadResource(m_hModule, res);
}
