#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <random>

//информационная метка любого изображенного треугольника
#define triangleName  "triangle_"
//информационная метка любого изображенной окружности
#define circleName    "circle_"
//информационная метка любого изображенного прямоугольника
#define rectName      "rect_"

#define delimFigureId '_'

//крайнее левое местоположение центра окружности
#define minXCentCircle -0.2
//крайнее правое местоположение центра окружности
#define maxXCentCircle  0.2

//крайнее нижнее местоположение центра окружности
#define minYCentCircle -0.3
//крайнее верхнее местоположение центра окружности
#define maxYCentCircle  0.3

//минимальный радиус окружности
#define minRadCircle 0.1
//максимальный радиус окружности
#define maxRadCircle 0.5

//крайняя левая координата треугольника или прямоугольника
#define minXCoord -0.9
//крайняя правая координата треугольника или прямоугольника
#define maxXCoord  0.9

//крайняя нижняя координата треугольника или прямоугольника
#define minYCoord -0.8
//крайняя верхняя координата треугольника или прямоугольника
#define maxYCoord  0.8

//число сигментов окружности
#define num_circle_segments 720
#define pi 3.1415926

//толщина линии (треугольника, окружности или прямоугольника)
#define lineThickness 1.0f
#define randParam 8192

//функция определения произвольного вещественного значения
//в указанном диапазоне между minValue и maxValue
inline double devRandomValueReal(double minValue, double maxValue)
{
    double random_double = minValue + (maxValue - minValue) * (std::rand() % randParam)/ randParam;
    return random_double;
}

//определяем числовой идентификатор удаляемой фигуры
inline int defFigureId(const std::string& figureInfo, char delim)
{
    int result = 0;
    std::stringstream ss(figureInfo);
    std::vector<std::string> elemsVector;
    elemsVector.resize(0);
    std::string item;
    while (std::getline(ss, item, delim))
    {
        elemsVector.push_back(item);
    }
    result = std::stoi(elemsVector[elemsVector.size()-1].c_str());
    return result;
}

//функция установки местоположения нового треугольника
inline void createTriangleVectorPoints(std::vector<double>& vectorFigureDimsProps)
{
    for (int count = 0; count <= 2; count++)
    {
        vectorFigureDimsProps.push_back(devRandomValueReal(minXCoord, maxXCoord));
        vectorFigureDimsProps.push_back(devRandomValueReal(minYCoord, maxYCoord));
    }
}

//функция установки местоположения новой окружности
inline void createCircleVectorPoints(std::vector<double>& vectorFigureDimsProps)
{
    vectorFigureDimsProps.push_back(devRandomValueReal(minXCentCircle, maxXCentCircle));
    vectorFigureDimsProps.push_back(devRandomValueReal(minYCentCircle, maxYCentCircle));
    vectorFigureDimsProps.push_back(devRandomValueReal(minRadCircle, maxRadCircle));
}

//функция установки местоположения нового прямоугольника
inline void createRectVectorPoints(std::vector<double>& vectorFigureDimsProps)
{
    for (int count = 0; count <= 1; count++)
    {
        vectorFigureDimsProps.push_back(devRandomValueReal(minXCoord, maxXCoord));
        vectorFigureDimsProps.push_back(devRandomValueReal(minYCoord, maxYCoord));
    }
}

#endif // TRANSFORMATION_H
