#include <oa/product/product_base.h>
#include <oa/product/product_enum.h>

namespace oa::product
{

    ProductBase::ProductBase() : m_prod_type{ProductType::kUndefined}
    {

    }

    ProductBase::ProductBase(ProductType type) : m_prod_type(type)
    {
    }

    ProductType ProductBase::Type() const noexcept
    {
        return m_prod_type;
    }
}
