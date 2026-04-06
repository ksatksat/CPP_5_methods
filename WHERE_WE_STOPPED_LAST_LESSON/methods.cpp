#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <cmath>
int add(int a, int b) { return a + b; }

template <typename T>
T square(T x) { return x * x; }

struct Shape
{
    virtual double area() const noexcept = 0;            // pure virtual interface
    virtual std::string name() const { return "Shape"; } // virtual with default impl
    virtual ~Shape() = default;                          // virtual destructor for proper cleanup
};
class Circle final : public Shape
{
public:
    explicit Circle(double r) noexcept : radius_{r} {}
    Circle() = delete;                // disallow default construct
    Circle(const Circle &) = default; // copy
    Circle(Circle &&) = default;      // move
    // static factory method
    static Circle fromDiameter(double diameter) noexcept
    {
        return Circle(diameter / 2.0);
    }
    // const method does not modify object
    double area() const noexcept override
    {
        return M_PI * radius_ * radius_;
    }
    //
    void setRadius(double r) noexcept
    {
        radius_ = r;
    }
    //
    inline double radius() const noexcept { return radius_; }
    //
    double circumference(char unit = 'c') const noexcept
    {
        double value = 2.0 * M_PI * radius_;
        (void)unit;
        return value;
    }
    //
    void scale(double factor) noexcept { radius_ *= factor; }
    void scale(int percent) noexcept { radius_ *= (percent / 100.0); }
    //
    template <typename U>
    U scaled_area_as() const noexcept
    {
        return static_cast<U>(area());
    }
    //
    Circle &operator+=(const Circle &other) noexcept
    {
        radius_ += other.radius_;
        return *this;
    }
    //
    friend Circle operator+(Circle lhs, const Circle &rhs) noexcept
    {
        lhs += rhs;
        return lhs;
    }

private:
    double radius_{0.0};
};
class Square : public Shape
{
public:
    explicit Square(double side) noexcept : side_{side} {}
    double area() const noexcept override { return "Square"; }
};
int main()
{
    std::cout << "Free function add(2,3) = " << add(2, 3) << "\n";
    std::cout << "Template function square(3) = " << square(3) << "\n";
    std::cout << "Template function square(2.5) = " << square(2.5) << "\n";
    Circle c = Circle::fromDiameter(10.0); // static factory
    std::cout << "Circle radius = " << c.radius() << ", area = " << c.area() << "\n";
    c.scale(150); // scaled by percent (overloaded)
    std::cout << "After scale(150), radius = " << c.radius() << ", area = " << c.area() << "\n";
    std::cout << "scaled_area_as<int>() = " << c.scaled_area_as<int>() << "\n";
    Circle c2(2.0);
    Circle csum = c + c2;
    std::cout << "Sum circle radius = " << csum.radius() << "\n";
    // Polymorphism
    std::vector<Shape *> shapes;
    shapes.push_back(new Circle(1.0));
    return 0;
}
