#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "figures.h"
#include "opengldrawer.h"
#include "transformation.h"

#include <QCloseEvent>
#include <QMenuBar> 
#include <QMainWindow>
#include <QVBoxLayout>
#include <QPointer>

//основное окно
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();
    
public slots:
    //слот определения действий с имеющимися фигурами на экране
    void slotCreateActionsFiguresMenu(const std::string& figureName, FigureType figureType,  int countFigures);

protected:
    //функция безопасного выхода из программы
    void closeEvent(QCloseEvent* event) override;  
    
private:
    //функция фиксации действий по менюшкам
    void createActions();

    //функция конкретизации действий с фигурами на экране
    void defFiguresActions(
        const std::string& figureName, FigureType figureType, int countFigures,
        QPointer<QMenu> deleteFiguresMenu, std::vector<QPointer<QAction>>& deleteFiguresActsVector
    );
    
private slots: 
    //функция изображения нового треугольника
    void drawTriangle();
    //функция изображения новой окружности
    void drawCircle();
    //функция изображения нового прямоугольника
    void drawRect(); 

    //функция удаления выбранного треугольника
    void deleteTriangle();
    //функция удаления выбранной окружности
    void deleteCircle();
    //функция удаления выбранного прямоугольника
    void deleteRect();
    
private:
    QPointer<openglDrawerWidget> m_openglDrawerWidget;

    //меню удаления треугольников
    QPointer<QMenu> m_deleteTrianglesMenu;
    //список действий по удалению имеющихся треугольников
    std::vector<QPointer<QAction>> m_deleteTrianglesActsVector;

    //меню удаления окружностей
    QPointer<QMenu> m_deleteCirclesMenu;
    //список действий по удалению имеющихся окружностей
    std::vector<QPointer<QAction>> m_deleteCirclesActsVector;

    //меню удаления прямоугольников
    QPointer<QMenu> m_deleteRectsMenu;
    //список действий по удалению имеющихся прямоугольников
    std::vector<QPointer<QAction>> m_deleteRectsActsVector;
   
    QPointer<QWidget>     m_mainWidget;
    QPointer<QVBoxLayout> m_mainLayout;
};

#endif // MAINWINDOW_H
