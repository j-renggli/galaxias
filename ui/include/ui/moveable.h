#pragma once

#include <memory>

namespace galaxias
{

class IIndexedVertices;

class IMoveable
{
public:
    virtual ~IMoveable() {}

    virtual std::unique_ptr<IIndexedVertices> geometry() = 0;

    virtual void update(double targetTime) = 0;
};

class Sphere : public IMoveable
{
protected:
    Sphere(size_t nbIterations);

private:
    std::unique_ptr<IIndexedVertices> geometry() override;

    size_t nbIterations_;
};

} // namespace galaxias
