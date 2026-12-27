#ifndef OA_PRODUCT_ENUM_H_
#define OA_PRODUCT_ENUM_H_

namespace oa::product
{
    enum class OA_PRODUCT_API ProductType
    {
        kUndefined,
        kFixedRateBond,
        kSwap,
        kForward,
        kCapfloor
    };
}

#endif // OA_PRODUCT_ENUM_H_
