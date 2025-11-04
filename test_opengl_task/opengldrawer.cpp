#include "opengldrawer.h"
#include "transformation.h"
#include "figures.h"

openglDrawerWidget::openglDrawerWidget(){
    //определили фабрику создания хранилища информации о расположении треугольников
    m_trianglesFactory = new FiguresFactory();
    //определили фабрику создания хранилища информации о расположении окружностей
    m_circlesFactory   = new FiguresFactory();
    //определили фабрику создания хранилища информации о расположении прямоугольников
    m_rectsFactory     = new FiguresFactory();

    //устанавливаем хранилище информации о расположении треугольников
    m_triangles = m_trianglesFactory->createTriangles();
    //устанавливаем хранилище информации о расположении окружностей
    m_circles   = m_circlesFactory->createCircles();
    //устанавливаем хранилище информации о расположении прямоугольников
    m_rects     = m_rectsFactory->createRects();
}

openglDrawerWidget::~openglDrawerWidget(){
    //в деструкторе освобождаем память, выделенную под рабочие компоненты
    delete m_trianglesFactory;
    delete m_circlesFactory  ;
    delete m_rectsFactory    ;

    delete m_triangles;
    delete m_circles  ;
    delete m_rects    ;
}

void openglDrawerWidget::initializeGL()
{
   initializeOpenGLFunctions();
   glClearColor(0.0, 0.0, 0.0, 1.0);
   
   glEnable(GL_DEPTH_TEST);
   glShadeModel(GL_FLAT);
   glEnable(GL_CULL_FACE);
}

void openglDrawerWidget::resizeGL(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glViewport(0, 0, (GLint)width, (GLint)height);
}

void openglDrawerWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //изображаем треугольники
    //(инкапсулируем вектор-список треугольников, полученный из полиморфных функций addGeomFigure или delGeomFigure)
    if (m_triangles->vectorFiguresDimsProps.size()>0)
        for (int count = 0; count <m_triangles->vectorFiguresDimsProps.size(); count++)
            showTriangle(m_triangles->vectorFiguresDimsProps[count]);
    
    //изображаем окружности (инкапсулируем вектор-список окружностей)
    //(инкапсулируем вектор-список треугольников, полученный из полиморфных функций addGeomFigure или delGeomFigure)
    if (m_circles->vectorFiguresDimsProps.size()>0)
        for (int count = 0; count <m_circles->vectorFiguresDimsProps.size(); count++)
            showCircle(m_circles->vectorFiguresDimsProps[count]);
       
    //изображаем прямоугольники (инкапсулируем вектор-список прямоугольников)
    //(инкапсулируем вектор-список треугольников, полученный из полиморфных функций addGeomFigure или delGeomFigure)
    if (m_rects->vectorFiguresDimsProps.size()>0)
        for (int count = 0; count <m_rects->vectorFiguresDimsProps.size(); count++)
            showRect(m_rects->vectorFiguresDimsProps[count]);
}

//включаем треугольник на экран openGl
void openglDrawerWidget::involvingTriangle()
{
    //в хранилище о расположении треугольников появляется информация о нахождении нового треугольника
    addGeomFigure(m_triangles, Triangle);
    //фиксируем информацию о всех появившихся треугольниках на экране для определения действий с ними
    emit signalFixFigures(triangleName, Triangle, m_triangles->vectorFiguresDimsProps.size());
    update();
}

//включаем окружность на экран openGl
void openglDrawerWidget::involvingCircle()
{
    //в хранилище о расположении треугольников появляется информация о нахождении новой окружности
    addGeomFigure(m_circles, Circle);
    //фиксируем информацию о всех появившихся окружностях на экране для определения действий с ними
    emit signalFixFigures(circleName, Circle, m_circles->vectorFiguresDimsProps.size());
    update();
}

//включаем прямоугольник на экран openGl
void openglDrawerWidget::involvingRect()
{
    //в хранилище о расположении треугольников появляется информация о нахождении нового прямоугольника
    addGeomFigure(m_rects, Rect);
    //фиксируем информацию о всех появившихся прямоугольниках на экране для определения действий с ними
    emit signalFixFigures(rectName, Rect, m_rects->vectorFiguresDimsProps.size());
    update();
}

//удаляем треугольник с экрана по ключевой информации triangleInfo
void openglDrawerWidget::deletingTriangle(const std::string& triangleInfo)
{
    //определяем идентификатор удаляемого треугольника
    int triangleId = defFigureId(triangleInfo, delimFigureId);
    //из хранилища хранения информации о расположении треугольников, удаляем
    //ту информацию, которая касается удаляемого треугольника
    delGeomFigure(m_triangles, triangleId);
    //фиксируем информацию о всех оставшихся треугольниках на экране для определения действий с ними
    emit signalFixFigures(triangleName, Triangle, m_triangles->vectorFiguresDimsProps.size());
    update();
}

//удаляем окружность с экрана по ключевой информации circleInfo
void openglDrawerWidget::deletingCircle(const std::string& circleInfo)
{
    //определяем идентификатор удаляемой окружности
    int circleId = defFigureId(circleInfo, delimFigureId);
    //из хранилища хранения информации о расположении окружностей, удаляем
    //ту информацию, которая касается удаляемой окружности
    delGeomFigure(m_circles, circleId);
    //фиксируем информацию о всех оставшихся окружностях на экране для определения действий с ними
    emit signalFixFigures(circleName, Circle, m_circles->vectorFiguresDimsProps.size());
    update();
}

//удаляем прямоугольник с экрана по ключевой информации rectInfo
void openglDrawerWidget::deletingRect(const std::string& rectInfo)
{
    //определяем идентификатор удаляемого прямоугольника
    int rectId = defFigureId(rectInfo, delimFigureId);
    //из хранилища хранения информации о расположении прямоугольников, удаляем
    //ту информацию, которая касается удаляемого прямоугольника
    delGeomFigure(m_rects, rectId);
    //фиксируем информацию о всех оставшихся прямоугольниках на экране для определения действий с ними
    emit signalFixFigures(rectName, Rect, m_rects->vectorFiguresDimsProps.size());
    update();
}

//изображаем каждый треугольник (треугольник изображается красной линией)
void openglDrawerWidget::showTriangle(const std::vector<double>& vectorFigureDimsProps)
{
    glBegin(GL_LINE_LOOP);
    glColor3d(1.0, 0.0, 0.0);
    for (int count = 0; count <= 2; count++)    glVertex2d(vectorFigureDimsProps[2*count], vectorFigureDimsProps[2*count+1]);
    glEnd();
}

//изображаем каждую окружность (окружность изображается зеленой линией)
void openglDrawerWidget::showCircle(const std::vector<double>& vectorFigureDimsProps)
{
    double centX = vectorFigureDimsProps[0];
    double centY = vectorFigureDimsProps[1];
    double rad   = vectorFigureDimsProps[2];

    glBegin(GL_LINE_LOOP);
    glColor3d(0.0, 1.0, 0.0);

    for (int count = 0; count < num_circle_segments; count++)
    {
        double theta = 2.0*pi*double(count)/double(num_circle_segments);
        double x = rad*cos(theta);
        double y = rad*sin(theta);
        glVertex2d(centX+x, centY + y);
    }

    glEnd();
    glLineWidth(lineThickness);
}

//изображаем каждый прямоугольник (прямоугольник изображается синей линией)
void openglDrawerWidget::showRect(const std::vector<double>& vectorFigureDimsProps)
{
    double InX = vectorFigureDimsProps[0];
    double InY = vectorFigureDimsProps[1];

    double FnX = vectorFigureDimsProps[2];
    double FnY = vectorFigureDimsProps[3];

    glBegin(GL_LINE_LOOP);
    glColor3d(0.0, 0.0, 1.0);
    glVertex2d(InX, InY);
    glVertex2d(InX, FnY);
    glVertex2d(FnX, FnY);
    glVertex2d(FnX, InY);
    glEnd();
}

//полиморфизм (добавление фигуры)
void openglDrawerWidget::addGeomFigure(Figures* figures, FigureType figureType)
{
    std::vector<double> vectorFigureDimsProps;
    switch (figureType)
    {
        case Triangle:
            //определяем местоположение нового треугольника
            createTriangleVectorPoints(vectorFigureDimsProps);
            break;
        case Circle:
            //определяем местоположение новой окружности
            createCircleVectorPoints(vectorFigureDimsProps);
            break;
        case Rect:
            //определяем местоположение нового прямоугольника
            createRectVectorPoints(vectorFigureDimsProps);
            break;
        default:
            break;
    }
    //пополняем хранилище расположения по определенному типу новой фигуры
    figures->vectorFiguresDimsProps.push_back(vectorFigureDimsProps);
}

//полиморфизм (удаление фигуры)
void openglDrawerWidget::delGeomFigure(Figures* figures, int figureId)
{
    auto iterVectorFigures = figures->vectorFiguresDimsProps.begin();
    //из хранилища местоположения фигур типа удаляемой фигуры удаляем информацию о ее расположении на экране по ее идентификатору
    figures->vectorFiguresDimsProps.erase(iterVectorFigures+figureId);
}
