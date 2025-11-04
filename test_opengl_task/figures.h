#ifndef FIGURES_H
#define FIGURES_H

#include<vector>

//перечисление изображаемых фигур (треугольник, окружность, прямоугольник)
enum FigureType {Triangle, Circle, Rect};

//выбран шаблон проектирования - абстрактная фабрика

//класс хранения информации о любой фигуре среди треугольника, окружности или прямоугольника
class Figures {
public:
    //вектор в котором содержится информация либо о расположении треугольников, окружностей или прямоугольников
    std::vector<std::vector<double>> vectorFiguresDimsProps;
};

//класс хранения информации о расположении треугольников
class Triangles: public Figures {
public:
    Triangles();
    ~Triangles() = default;
};

//класс хранения информации о расположении окружностей
class Circles: public Figures {
public:
    Circles();
    ~Circles() = default;
};

//класс хранения информации о расположении прямоугольников
class Rects: public Figures {
public:
    Rects();
    ~Rects() = default;
};

//абстрактный класс создания информации о фигурах
class AbstractFiguresFactory {
public:
    virtual Figures* createTriangles() = 0;
    virtual Figures* createCircles()   = 0;
    virtual Figures* createRects()     = 0;
};

//обычное наследование (класс производящий фигуры наследуем от абстрактного класса)
class FiguresFactory: public AbstractFiguresFactory {
public:
    Figures* createTriangles() override;
    Figures* createCircles() override;
    Figures* createRects() override;
};
#endif // FIGURES_H
