#ifndef __ITEMS_H__
#define __ITEMS_H__
#include <vector>
#include <memory>
#include <map>
#include <fstream>

class Shape {
public:
    virtual std::pair<std::pair<double, double>, std::pair<double, double>> bounding_box() const = 0; 
    virtual std::pair<std::pair<double, double>, std::pair<double, double>> back_to_shape() const = 0;
    virtual ~Shape() = default;

}; //Shape

class Rectangle: public Shape {
public:
    Rectangle(std::pair<double, double> lole, std::pair<double, double> upri);
    std::pair<std::pair<double, double>, std::pair<double, double>> bounding_box() const override; 
    std::pair<std::pair<double, double>, std::pair<double, double>> back_to_shape() const override;
    
private:
    std::pair<double, double> m_lole = {0,0};
    std::pair<double, double> m_upri = {1,1};

}; //Rectangle

class Slide {
public:
    std::shared_ptr<class Shape> getShape(int ID);
    void addShape(std::shared_ptr<class Shape> sp);
    void removeShape(int ID);
    void removeShape();
    int getNumberOfShapes() const { return numberOfShapes; }
private:
    std::vector<std::pair<int, std::shared_ptr<class Shape>>> m_shapes;
    int numberOfShapes = 0;
}; //Slide

class Project {
public:
    Project();
    Slide& getSlide(int ID);
    void addSlide(int ID);
    void removeSlide();
    void removeSlide(int ID);
    std::ofstream csv_serialize(const std::string& filename) const;

private:
    std::vector<std::pair<int, Slide>> m_slides;
    int numberOfSlides = 1;

}; //Project

#endif //__ITEMS_H__