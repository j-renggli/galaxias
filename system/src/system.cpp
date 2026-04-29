#include <system/system.h>

#include "bodies/planet.h"
#include "bodies/star.h"
#include <math/bounded_quantity.h>
#include <math/rng/fixed_proba.h>
#include <math/rng/poisson.h>
#include <math/rng/prng.h>


namespace galaxias
{

namespace qty = math::quantity;

namespace system
{

namespace
{

using Rng = math::rng::Random;

std::string generateName(Rng&& dice)
{
    auto length = dice.uniform(math::Range<size_t>(4, 10));
    static constexpr auto vowels = "aeiouy";
    static constexpr auto consonants = "bcdfghjklmnpqrstvwxz";
    std::string name;
    name.resize(length);
    for (size_t i = 0; i < length; ++i)
    {
        const auto j = dice.uniform(math::Range<size_t>(0, i % 2 ? 6 : 20));
        const char* letters = i % 2 ? vowels : consonants;
        name[i] = letters[j];
    }
    name[0] += 'A' - 'a';
    return name;
}

template <class T>
void shuffle(T& container, Rng dice)
{
    std::ranges::shuffle(container, dice.generator());
}

bool isStar(const SolarMass& mass) { return mass.value() > 0.075; }

} // namespace

class System : public ISystem
{
public:
    System(SystemIdentifier&& identifier);
    virtual ~System() {}

    void initialise();

    const orbit::coordinates::GalactoCentric& galacticCoords() const override { return identifier_.coordinates(); }

private:
    SystemIdentifier identifier_;
    const std::string name_;
};

System::System(SystemIdentifier&& identifier)
    : identifier_{std::move(identifier)}
    , name_{generateName(Rng{identifier_.dice()})}
{
}

void System::initialise()
{
    Rng systemDice(identifier_.dice());

    // All bodies in the system, in no particular order
    std::vector<std::shared_ptr<Body>> bodies;

    // Add stars with their basic characteristics
    {
        Rng starDice{systemDice};
        const size_t starsCount =
            1 + starDice.realisation(math::rng::FixThenHalve<float>({0.321, 0.479, 0.114, 0.044, 0.022, 0.010}),
                                     math::rng::FixThenHalve<float>());
        for (size_t i = 0; i < starsCount; ++i)
        {
            bodies.push_back(std::make_shared<Star>(Rng{systemDice}));
        }
    }

    // Add planets with their basic characteristics
    {
        Rng planetDice{systemDice};
        const size_t planetCount = 1 + planetDice.realisation(math::rng::PoissonDistribution<float>(8.f),
                                                              math::rng::PoissonDistribution<float>());
        for (size_t i = 0; i < planetCount; ++i)
        {
            bodies.push_back(std::make_shared<Planet>(Rng{planetDice}));
        }
    }

    // Reorder bodies randomly, yielding a hierarchy for the system (A > B => B
    // orbits A, A < B => B is new attractor)
    shuffle(bodies, systemDice);
    auto attractor = std::find_if(
        bodies.begin(), bodies.end(), [](const std::shared_ptr<Body>& body) { return isStar(body->mass()); });
    for (auto next = bodies.begin(); next != bodies.end(); ++next)
    {
        if (next == attractor)
        {
            continue;
        }

        if ((*next)->mass() > (*attractor)->mass() && isStar((*next)->mass()))
        {
            // Swap the attractor and the current star under consideration
            std::swap(*attractor, *next);
        }

        (*attractor)->addChild(*next);
        *next = nullptr;
    }
}

std::unique_ptr<ISystem> ISystem::create(SystemIdentifier&& identifier)
{
    auto system = std::make_unique<System>(std::move(identifier));
    system->initialise();
    return system;
}

} // namespace system
} // namespace galaxias
