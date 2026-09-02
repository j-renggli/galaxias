#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace galaxias
{

class Variable
{
    enum class BaseType
    {
        Int,
        Float,
    };

    enum class Elements
    {
        Scalar,
        Pair,
        Triplet,
        Quadruplet,
    };

    enum class Bytes
    {
        One,
        Two,
        Four,
    };

    Variable(BaseType type, Elements count, Bytes bytes)
        : type_{type}
        , count_{count}
        , bytes_{bytes}
    {
    }

private:
    BaseType type_;
    Elements count_;
    Bytes bytes_;
};

struct Vertex
{
    std::array<float, 3> pos;
    std::array<float, 3> col;
};

class IIndexedVertices
{
public:
    virtual ~IIndexedVertices() {}

    virtual std::span<const int8_t> vertices() const = 0;
    virtual std::span<const uint16_t> indices() const = 0;

    virtual std::vector<Variable> shaderVariables() = 0;
};

template <class T>
class WrappedIndexedVertices : public IIndexedVertices
{
public:
    WrappedIndexedVertices(T&& vertices, std::vector<uint16_t>&& indices)
        : vertices_{std::move(vertices)}
        , indices_{std::move(indices)}
    {
    }

    std::span<const int8_t> vertices() const override
    {
        return std::span<const int8_t>{reinterpret_cast<const int8_t*>(vertices_.data()),
                                       vertices_.size() * sizeof(typename T::value_type)};
    }
    std::span<const uint16_t> indices() const override
    {
        return std::span<const uint16_t>{indices_.data(), indices_.size()};
    }

    std::vector<Variable> shaderVariables() override { return {}; }

protected:
    const T vertices_;
    const std::vector<uint16_t> indices_; // TODO: may be uint32_t too
};

} // namespace galaxias
