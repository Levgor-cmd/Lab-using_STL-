// Var 4: Rectangle and RectangularParallelepiped

#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <unordered_set>
#include <string>

class Rectangle
{
protected:
    double length;
    double width;

public:
    Rectangle() : length(0), width(0) {}

    Rectangle(double l, double w) : length(l), width(w) {}

    virtual double area() const
    {
        return length * width;
    }

    double getLength() const { return length; }
    double getWidth() const { return width; }

    bool operator<(const Rectangle& other) const
    {
        if (area() != other.area())
            return area() < other.area();
        if (length != other.length)
            return length < other.length;
        return width < other.width;
    }

    bool operator==(const Rectangle& other) const
    {
        return length == other.length && width == other.width;
    }

    friend std::ostream& operator<<(std::ostream& os, const Rectangle& rect)
    {
        os << "Rectangle: " << rect.length << " x " << rect.width
        << ", area = " << rect.area();
        return os;
    }
};

class RectangularParallelepiped : public Rectangle
{
protected:
    double height;

public:
    RectangularParallelepiped() : Rectangle(), height(0) {}

    RectangularParallelepiped(double l, double w, double h)
    : Rectangle(l, w), height(h) {}

    double area() const override
    {
        return length * width * height;
    }

    double getHeight() const { return height; }

    bool operator==(const RectangularParallelepiped& other) const
    {
        return length == other.length &&
        width == other.width &&
        height == other.height;
    }

    friend std::ostream& operator<<(std::ostream& os, const RectangularParallelepiped& rp)
    {
        os << "Parallelepiped: " << rp.length << " x " << rp.width << " x " << rp.height
        << ", volume = " << rp.area();
        return os;
    }
};

struct ParallelepipedHasher
{
    std::hash<double> double_hash;

    size_t operator()(const RectangularParallelepiped& rp) const
    {
        const size_t coef = 2946901;
        return coef * coef * double_hash(rp.getLength()) +
        coef * double_hash(rp.getWidth()) +
        double_hash(rp.getHeight());
    }
};

int main()
{
    std::ifstream input("input.txt");
    if (!input.is_open())
    {
        std::cerr << "Error!" << std::endl;
        return 1;
    }

    std::string line;
    double l, w, h;

    std::set<Rectangle> rect_set;
    std::unordered_set<RectangularParallelepiped, ParallelepipedHasher> parallelepiped_un_set;

    while (std::getline(input, line))
    {
        std::stringstream ss(line);
        ss >> l >> w >> h;

        rect_set.insert(Rectangle(l, w));
        parallelepiped_un_set.insert(RectangularParallelepiped(l, w, h));
    }
    input.close();

    std::cout << "set<Rectangle> (sorted by area):" << std::endl;
    for (const auto& rect : rect_set)
    {
        std::cout << rect << std::endl;
    }

    std::cout << std::endl;
    std::cout << "unordered_set<RectangularParallelepiped>:" << std::endl;
    for (const auto& rp : parallelepiped_un_set)
    {
        std::cout << rp << std::endl;
    }

    return 0;
}
