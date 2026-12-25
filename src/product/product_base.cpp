#include <oa/product/product_base.h>
#include <oa/product/product_enum.h>

namespace oa::product
{
    ProductType ProductBase::Type(void) const noexcept
    {
        return m_prod_type;
    }

    ProductBase::ProductBase(void) : m_prod_type(ProductType::kProductBase)
    {

    }
}
