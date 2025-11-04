#include "figures.h"

Triangles::Triangles():Figures(){}
//фабрика создания хранилища информации о расположении треугольников
Figures* FiguresFactory::createTriangles(){ return new Triangles(); }

Circles::Circles():Figures(){}
//фабрика создания хранилища информации о расположении окружностей
Figures* FiguresFactory::createCircles(){ return new Circles(); }

Rects::Rects():Figures(){}
//фабрика создания хранилища информации о расположении прямоугольников
Figures* FiguresFactory::createRects(){ return new Rects(); }
