#ifndef OA_PRODUCT_BASE_H_
#define OA_PRODUCT_BASE_H_

#include "oa/dllexport.h"
#include "product_enum.h"

namespace oa::product
{
    class OA_PRODUCT_API ProductBase
    {
        public:
            virtual ~ProductBase() = default;
            // pure virtual function this must be implemented in every child class
            ProductType Type() const noexcept;
            ProductBase();
            ProductBase(ProductType type);
        protected:
            ProductType m_prod_type{};

    };
}
#endif
