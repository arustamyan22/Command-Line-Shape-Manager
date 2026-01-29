#include "items.h"
#include <stdexcept>

Rectangle::Rectangle(std::pair<double, double> lole, std::pair<double, double> upri) 
{
    if (lole.first < upri.first && lole.second < upri.second) {
        m_lole = lole;
        m_upri = upri;
    }
    else {
        throw std::runtime_error{"invalid coordinates for rectangle: "};
    }
}

std::pair<std::pair<double, double>, std::pair<double, double>> Rectangle::bounding_box() const {
    
    return {{m_lole.first, m_upri.second}, {m_upri.second - m_lole.second, m_upri.first - m_lole.first}};
} 

std::pair<std::pair<double, double>, std::pair<double, double>> Rectangle::back_to_shape() const {
    return {m_lole, m_upri};
}

std::shared_ptr<class Shape> Slide::getShape(int ID) {
    return m_shapes[ID-1].second;
}

void Slide::addShape(std::shared_ptr<class Shape> sp) {
    numberOfShapes++;
    m_shapes.push_back({numberOfShapes, std::move(sp)});
}

void Slide::removeShape() {
    m_shapes.pop_back();
    numberOfShapes--;
}

void Slide::removeShape(int ID) {
    for(int i = ID; i < numberOfShapes; i++) {
        --(m_shapes[i].first);
    }
    m_shapes.erase(m_shapes.cbegin() + ID - 1);
    numberOfShapes--;
}

Project::Project() {
    Slide firstSlide{};
    m_slides.push_back({1, firstSlide});
}

Slide& Project::getSlide(int ID) {
    if (ID < 1 || ID > numberOfSlides) {
        throw std::out_of_range("Invalid slide ID");
    }
    return m_slides[ID-1].second;
}

void Project::addSlide(int ID) {
    if (ID <= numberOfSlides + 1) {
        m_slides.emplace(m_slides.cbegin() + ID - 1, ID, Slide{});
        numberOfSlides++;
        for (int i = ID; i < m_slides.size(); ++i) {
            m_slides[i].first = i + 1;
        }
    }

    else {
        throw std::runtime_error{"There are too few slides: "};
    }
}

void Project::removeSlide() {
    m_slides.pop_back();
    numberOfSlides--;
}

void Project::removeSlide(int ID) {
    for(int i = ID; i < numberOfSlides; i++) {
        --(m_slides[i].first);
    }
    m_slides.erase(m_slides.cbegin() + ID - 1);
    numberOfSlides--;
}

std::ofstream Project::csv_serialize(const std::string& filename) const {
    std::ofstream file{filename};
    
    for(auto elem : m_slides) {
        file << "Slide" << "," << elem.first << std::endl;
        for(int i = 0; i < elem.second.getNumberOfShapes(); ++i) {
            file << "Shape" << "," << i + 1 << ",";
            file << elem.second.getShape(i + 1)->back_to_shape().first.first << "," 
                 << elem.second.getShape(i + 1)->back_to_shape().first.second << ","
                 << elem.second.getShape(i + 1)->back_to_shape().second.first << ","
                 << elem.second.getShape(i + 1)->back_to_shape().second.second << std::endl;
        }
    }

    return file;
}