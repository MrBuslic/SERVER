#ifndef _CLOADAPI_MOCK_HPP_
#define _CLOADAPI_MOCK_HPP_

#include <gmock/gmock.h>
#include "OMNIBUSModule.h"

class OmnibusModule_mock : public OMNIBUSModule
{
public:
	friend struct Loki::CreateUsingNew<OmnibusModule_mock>;
	MOCK_METHOD1(WatchForOKs, void(const QVariantList& oks));
	MOCK_METHOD3(SendDir, void(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout));
  //MOCK_METHOD2(uploadFile, int(TestRAIS_API::CLOUD_CONTAINER clouds, const std::string& fname));
};

#endif