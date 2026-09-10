#include <ui/moveable.h>

#include <ui/indexed_vertices.h>

#include <cmath>
#include <map>

namespace galaxias
{

Sphere::Sphere(size_t nbIterations)
    : nbIterations_{nbIterations}
{
}

std::unique_ptr<IIndexedVertices> Sphere::geometry()
{
    using Point = std::array<float, 3>;
    std::vector<Point> points = {
        {0.f, 0.f, 1.f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, -1.f}};
    std::vector<uint16_t> triangles = {0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 1, 5, 2, 1, 5, 3, 2, 5, 4, 3, 5, 1, 4};

    // Map
    using Mapping = std::map<Point, uint16_t>;
    Mapping mapping;
    for (size_t i = 0; i < points.size(); ++i)
    {
        mapping[points[i]] = i;
    }

    // Iterate
    auto middle = [](const Point& a, const Point& b)
    {
        const Point mid{(a[0] + b[0]) / 2.f, (a[1] + b[1]) / 2.f, (a[2] + b[2]) / 2.f};
        const float norm = sqrt(mid[0] * mid[0] + mid[1] * mid[1] + mid[2] * mid[2]);
        return Point{mid[0] / norm, mid[1] / norm, mid[2] / norm};
    };
    auto indexOf = [&mapping, &points](const Point& pt) -> uint16_t
    {
        auto it = mapping.find(pt);
        if (it == mapping.end())
        {
            mapping[pt] = points.size();
            points.push_back(pt);
            it = mapping.find(pt);
        }

        return it->second;
    };
    for (size_t iter = 0; iter < nbIterations_; ++iter)
    {
        std::vector<uint16_t> reIndexed;
        for (size_t i = 0; i < triangles.size(); i += 3)
        {
            const uint16_t i0 = triangles.at(i + 0);
            const uint16_t i1 = triangles.at(i + 1);
            const uint16_t i2 = triangles.at(i + 2);
            const auto& pt0 = points.at(i0);
            const auto& pt1 = points.at(i1);
            const auto& pt2 = points.at(i2);
            const Point a = middle(pt0, pt1);
            const Point b = middle(pt1, pt2);
            const Point c = middle(pt0, pt2);
            const uint16_t ia = indexOf(a);
            const uint16_t ib = indexOf(b);
            const uint16_t ic = indexOf(c);
            reIndexed.push_back(i0);
            reIndexed.push_back(ia);
            reIndexed.push_back(ic);
            reIndexed.push_back(i1);
            reIndexed.push_back(ib);
            reIndexed.push_back(ia);
            reIndexed.push_back(i2);
            reIndexed.push_back(ic);
            reIndexed.push_back(ib);
            reIndexed.push_back(ia);
            reIndexed.push_back(ib);
            reIndexed.push_back(ic);
        }

        std::swap(triangles, reIndexed);
    }

    // Convert
    std::vector<Vertex> vertices;
    vertices.reserve(points.size());
    for (const auto& pt : points)
    {
        vertices.push_back(Vertex{pt, {(pt[0] + 1.f) / 2.f, (pt[1] + 1.f) / 2.f, (pt[2] + 1.f) / 2.f}});
    }

    // Return
    return std::make_unique<WrappedIndexedVertices<std::vector<Vertex>>>(std::move(vertices), std::move(triangles));
}

} // namespace galaxias
