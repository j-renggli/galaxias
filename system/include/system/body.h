#pragma once

#include <orbit/centerofmass.h>

#include <memory>

namespace galaxias
{

namespace qty = math::quantity;

namespace system
{

class IBody
{
public:
    virtual ~IBody() {}

    virtual qty::Kilogram mass() const = 0;

    virtual qty::Metre sphereOfInfluence() const = 0;
};

class Body : public IBody, public std::enable_shared_from_this<Body>
{
public:
    void addChild(const std::shared_ptr<Body>& child)
    {
        auto previousParent = child->parent_.lock();
        if (previousParent)
        {
            throw std::logic_error("Child already has a parent, not handled yet !");
        }

        child->parent_ = shared_from_this();
        children_.push_back(child);
    }

    std::shared_ptr<Body> parent() const { return parent_.lock(); }

    const std::vector<std::shared_ptr<Body>>& children() const { return children_; }

private:
    std::unique_ptr<orbit::CenterOfMass> com_;

    std::weak_ptr<Body> parent_;
    std::vector<std::shared_ptr<Body>> children_;
};

} // namespace system
} // namespace galaxias
