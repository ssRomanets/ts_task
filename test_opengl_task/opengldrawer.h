#ifndef OPENGLDRAWER_H
#define OPENGLDRAWER_H

#include <QtOpenGL>
#include <QOpenGLFunctions_1_1>

#include "figures.h"
#include "memory"

//виджет визуализации геометрических фигур
class openglDrawerWidget :  public QGLWidget, public QOpenGLFunctions_1_1
{
    Q_OBJECT
    
public:
    explicit openglDrawerWidget();
    ~openglDrawerWidget();

public:
    //функция включения нового треугольника
    void involvingTriangle();
    //функция включения новой окружности
    void involvingCircle();
    //функция включения нового прямоугольника
    void involvingRect();
    
    //функция удаления имеющегося треугольника по основной информации triangleInfo
    void deletingTriangle(const std::string& triangleInfo);
    //функция удаления имеющейся окружности по основной информации circleInfo
    void deletingCircle  (const std::string& circleInfo  );
     //функция удаления имеющегося прямоугольника по основной информации rectInfo
    void deletingRect    (const std::string& rectInfo    );
    
signals:
    //сигнал о начале формирования действий с имеющимися изображенными фигурами
    //(после их добавления или удаления)
    void signalFixFigures(const std::string& figureName, FigureType figureType,  int countFigures);
    
protected:    
    //функция инициализации openGL
    void initializeGL() override;
    //функция по размерности экрана в openGL
    void resizeGL(int width, int height) override;
    //функция действий по рисованию в openGL
    void paintGL() override;

public:
    //указатель на фабрику создания хранилища информации о расположении всех изображаемых треугольников
    FiguresFactory* m_trianglesFactory;
    //указатель на фабрику создания хранилища информации о расположении всех изображаемых окружностей
    FiguresFactory* m_circlesFactory;
    //указатель на фабрику создания хранилища информации о расположении всех изображаемых прямоугольников
    FiguresFactory* m_rectsFactory;

    //указатель на класс хранения данных по треугольникам
    Figures* m_triangles;
    //указатель на класс хранения данных по окружностям
    Figures* m_circles;
    //указатель на класс хранения данных по прямоугольникам
    Figures* m_rects;

private:
    //функция показа нового треугольника
    void showTriangle(const std::vector<double>& vectorFigureDimsProps);
    //функция показа новой окружности
    void showCircle(const std::vector<double>& vectorFigureDimsProps);
    //функция показа нового прямоугольника
    void showRect(const std::vector<double>& vectorFigureDimsProps);
    
    //полиморфная функция (добавление любой фигуры)
    void addGeomFigure(Figures* figures, FigureType figureType);
    //полиморфная функция (удаление любой фигуры)
    void delGeomFigure(Figures* figures, int figureId);
};

#endif // OPENGLDRAWER_H
