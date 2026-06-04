#pragma once

#include <system/body.h>

#include <memory>

namespace galaxias
{

namespace system
{

class Body : public IBody, public std::enable_shared_from_this<Body>
{
public:
    Body() = delete;
    Body(uint64_t uid)
        : uid_{uid}
    {
    }
    Body(const Body&) = delete;
    Body(Body&&) noexcept = default;
    ~Body() = default;

    Body& operator=(const Body&&) = delete;
    Body& operator=(Body&&) noexcept = default;

    void addChild(const std::shared_ptr<Body>& child);

    std::shared_ptr<Body> parent() const { return parent_.lock(); }

    const std::vector<std::shared_ptr<Body>>& children() const { return children_; }

    void setOrbitalElements(const math::quantity::Metre& lu, const qty::Second& t0);

    uint64_t uid() const { return uid_; }

    std::shared_ptr<orbit::CenterOfMass> centerOfMass() const { return com_; }

private:
    uint64_t uid_;

    std::shared_ptr<orbit::CenterOfMass> com_;

    std::weak_ptr<Body> parent_;
    std::vector<std::shared_ptr<Body>> children_;
};

} // namespace system
} // namespace galaxias
