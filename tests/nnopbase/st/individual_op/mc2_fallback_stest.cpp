#include <gtest/gtest.h>
#include "mockcpp/mockcpp.hpp"
#include "depends/mmpa/mmpa_stub.h"
#include "executor/indv_mc2_aicpu.h"
#include "utils/indv_lib_wrapper.h"
#include "utils/indv_soc.h"

namespace {
HcclResult Mc2AllocResource(HcclComm, void*, void*, void**) { return HCCL_E_PARA; }

class MissingCcuLaunchStub : public Adx::MmpaStub {
public:
    void* mmDlsym(void*, const char* name) override
    {
        return std::string(name) == "HcclAllocComResourceByTiling" ?
                   reinterpret_cast<void*>(Mc2AllocResource) : nullptr;
    }
};

class Mc2FallbackStest : public testing::Test {
protected:
    void SetUp() override
    {
        auto& soc = nnopbase::IndvSoc::GetInstance();
        originalSoc_ = soc.socVersion;
        originalInit_ = soc.isInit;
        soc.socVersion = nnopbase::OPS_SUBPATH_ASCEND950;
        soc.isInit = true;
        Adx::MmpaStub::GetInstance()->Install(&stub_);
        ASSERT_EQ(nnopbase::IndvMc2ClientWrapper::GetInstance().IndvMc2ClientWrapperInit("libmc2_client.so"), OK);
        executor_.args = &executor_.ownArgs;
        executor_.mc2.serverType = NNOPBASE_HCCL_SERVER_TYPE_CCU;
        executor_.mc2.commHandles.push_back(&context_);
        MOCKER(Mc2AllocResource).expects(exactly(0));
    }

    void TearDown() override
    {
        auto& soc = nnopbase::IndvSoc::GetInstance();
        soc.socVersion = originalSoc_;
        soc.isInit = originalInit_;
        Adx::MmpaStub::GetInstance()->UnInstall();
        GlobalMockObject::verify();
    }

    MissingCcuLaunchStub stub_;
    std::string originalSoc_;
    bool originalInit_ = false;
    int context_ = 0;
    NnopbaseExecutor executor_{};
};

TEST_F(Mc2FallbackStest, MissingLaunchFallsBackToHcclAndUsesFusionLaunch)
{
    MOCKER_CPP(&nnopbase::IndvHcclWrapper::HcclAllocComResourceByTiling)
        .expects(once()).will(returnValue(OK));
    ASSERT_EQ(NnopbaseGetHcomResource(&executor_, nullptr), OK);
    ASSERT_TRUE(executor_.mc2.fallback);
    ASSERT_EQ(executor_.mc2.contextAddrs.size(), 1U);
    executor_.mc2.contextAddrs[0] = &context_;
    MOCKER(NnopbaseFusionKernelLaunch).expects(once()).will(returnValue(OK));
    EXPECT_EQ(NnopbaseMC2KernelLaunch(&executor_, nullptr), OK);
}

TEST_F(Mc2FallbackStest, MissingLaunchPropagatesHcclAllocationFailure)
{
    MOCKER_CPP(&nnopbase::IndvHcclWrapper::HcclAllocComResourceByTiling)
        .expects(once()).will(returnValue(ACLNN_ERR_INNER));
    EXPECT_EQ(NnopbaseGetHcomResource(&executor_, nullptr), ACLNN_ERR_INNER);
    EXPECT_TRUE(executor_.mc2.fallback);
}

TEST_F(Mc2FallbackStest, MissingLaunchDoesNotBypassA6CcuFallbackRestriction)
{
    MOCKER_CPP(&nnopbase::IndvHcclWrapper::HcclAllocComResourceByTiling).expects(exactly(0));
    for (const auto* soc : {nnopbase::OPS_SUBPATH_ASCEND960DT, nnopbase::OPS_SUBPATH_ASCEND960PR}) {
        nnopbase::IndvSoc::GetInstance().socVersion = soc;
        EXPECT_EQ(NnopbaseGetHcomResource(&executor_, nullptr), ACLNN_ERR_INNER);
        EXPECT_FALSE(executor_.mc2.fallback);
    }
}
}
