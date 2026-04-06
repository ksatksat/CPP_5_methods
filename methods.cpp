// methods_examples.cpp
#include <iostream>
#include <string>
#include <utility> // std::move
#include <vector>
#include <cmath> // std::sqrt

// --- free function (not a member) ---
int add(int a, int b) { return a + b; }

// --- function template (free) ---
template <typename T>
T square(T x) { return x * x; }

// --- abstract interface: pure virtual methods ---
struct Shape
{
    virtual double area() const noexcept = 0;            // pure virtual (interface)
    virtual std::string name() const { return "Shape"; } // virtual with default impl
    virtual ~Shape() = default;                          // virtual destructor for proper cleanup
};

// --- concrete class with many method forms ---
class Circle final : public Shape
{
public:
    // constructors
    explicit Circle(double r) noexcept : radius_{r} {}
    Circle() = delete; // disallow default construction

    // copy / move (use defaulted implementations here)
    Circle(const Circle &) = default;
    Circle(Circle &&) noexcept = default;

    // static factory method
    static Circle fromDiameter(double diameter) noexcept
    {
        return Circle(diameter / 2.0);
    }

    // const method (does not modify object), noexcept promise
    double area() const noexcept override
    {
        return M_PI * radius_ * radius_;
    }

    // non-const method (mutates)
    void setRadius(double r) noexcept
    {
        radius_ = r;
    }

    // const accessor (getter) using trailing return type and inline
    inline double radius() const noexcept { return radius_; }

    // method with default parameter
    double circumference(char unit = 'c') const noexcept
    {
        double value = 2.0 * M_PI * radius_;
        // unit argument just demonstrates default params; not meaningful here
        (void)unit;
        return value;
    }

    // overloaded method
    void scale(double factor) noexcept { radius_ *= factor; }
    void scale(int percent) noexcept { radius_ *= (percent / 100.0); }

    // method template (member template)
    template <typename U>
    U scaled_area_as() const noexcept
    {
        return static_cast<U>(area());
    }

    // operator overload (friend to allow symmetric syntax if needed)
    Circle &operator+=(const Circle &other) noexcept
    {
        radius_ += other.radius_;
        return *this;
    }

    // friend free-function operator (non-member)
    friend Circle operator+(Circle lhs, const Circle &rhs) noexcept
    {
        lhs += rhs; // reuse += implementation
        return lhs;
    }

private:
    double radius_{0.0};
};

// --- another concrete class demonstrating polymorphism ---
class Square : public Shape
{
public:
    explicit Square(double side) noexcept : side_{side} {}
    double area() const noexcept override { return side_ * side_; }
    std::string name() const override { return "Square"; } // override default name()
private:
    double side_;
};

// --- small utility showing noexcept and conditional noexcept usage ---
void maybeThrow(bool b) noexcept(false)
{ // explicitly allows throwing
    if (b)
        throw std::runtime_error("example");
}

// --- usage in main ---
int main()
{
    std::cout << "Free function add(2,3) = " << add(2, 3) << "\n";
    std::cout << "Template square(3) = " << square(3) << ", square(2.5) = " << square(2.5) << "\n\n";

    Circle c = Circle::fromDiameter(10.0); // static factory
    std::cout << "Circle radius = " << c.radius() << ", area = " << c.area() << "\n";
    c.scale(150); // scale by percent (overloaded)
    std::cout << "After scale(150), radius = " << c.radius() << ", circumference = " << c.circumference() << "\n";
    std::cout << "scaled_area_as<int>() = " << c.scaled_area_as<int>() << "\n\n";

    Circle c2(2.0);
    Circle csum = c + c2; // operator+
    std::cout << "Sum circle radius = " << csum.radius() << "\n\n";

    // Polymorphism
    std::vector<Shape *> shapes;
    shapes.push_back(new Circle(1.0));
    shapes.push_back(new Square(2.0));

    for (Shape *s : shapes)
    {
        std::cout << s->name() << " area = " << s->area() << "\n"; // virtual dispatch
    }

    // cleanup
    for (Shape *s : shapes)
        delete s;

    // demonstrate exception specification (note: not throwing here)
    try
    {
        maybeThrow(false);
        std::cout << "maybeThrow(false) did not throw\n";
    }
    catch (...)
    {
        std::cout << "caught\n";
    }

    return 0;
}
