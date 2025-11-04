#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent)
{
    //создаем действия приложения
    createActions();

    m_openglDrawerWidget = new openglDrawerWidget();

    m_mainWidget = new QWidget();
    m_mainLayout = new QVBoxLayout;
    m_mainLayout->addWidget(m_openglDrawerWidget);
    m_mainWidget->setLayout(m_mainLayout);
    setCentralWidget(m_mainWidget);

    connect(m_openglDrawerWidget, &openglDrawerWidget::signalFixFigures, this, &MainWindow::slotCreateActionsFiguresMenu);

    //список действий по удалению треугольников в начале программы на всякий случай очищаем
    m_deleteTrianglesActsVector.resize(0);
    //список действий по удалению окружностей в начале программы на всякий случай очищаем
    m_deleteCirclesActsVector.resize(0);
    //список действий по удалению прямоугольников в начале программы на всякий случай очищаем
    m_deleteRectsActsVector.resize(0);
}

MainWindow::~MainWindow(){}

//безопасный выход из приложения
void MainWindow::closeEvent(QCloseEvent *event)
{
    event->accept();
}

//определяемся с действиями по приложению
void MainWindow::createActions()
{
    QPointer<QMenu> drawMenu {menuBar()->addMenu(tr("&Рисунки"))};
    
    //действие отрисовки треугольника
    QPointer<QAction> drawTriangleAct {new QAction(tr("Нарисовать треугольник..."), this)};
    connect(drawTriangleAct, &QAction::triggered, this, &MainWindow::drawTriangle);
    drawMenu->addAction(drawTriangleAct);
    
    //действие отрисовки окружности
    QPointer<QAction> drawCircleAct {new QAction(tr("Нарисовать окружность..."), this)};
    connect(drawCircleAct, &QAction::triggered, this, &MainWindow::drawCircle);
    drawMenu->addAction(drawCircleAct);
    
    //действие отрисовки прямоугольника
    QPointer<QAction> drawRectAct {new QAction(tr("Нарисовать прямоугольник..."), this)};
    connect(drawRectAct, &QAction::triggered, this, &MainWindow::drawRect);
    drawMenu->addAction(drawRectAct);
    
    QPointer<QMenu> toolsMenu {menuBar()->addMenu(tr("&Инструменты"))};
    
    //определяем менюшку по удалению изображенных треугольников
    m_deleteTrianglesMenu    = toolsMenu->addMenu(tr("&Удалить треугольники..."));
    //определяем менюшку по удалению изображенных окружностей
    m_deleteCirclesMenu      = toolsMenu->addMenu(tr("&Удалить окружности..."));
    //определяем менюшку по удалению изображенных прямоугольников
    m_deleteRectsMenu   = toolsMenu->addMenu(tr("&Удалить прямоугольники..."));
    toolsMenu->addSeparator();
    
    QPointer<QAction> closeAct {toolsMenu->addAction(tr("&Закрыть окно"), this, &MainWindow::close)};
    closeAct->setShortcut(tr("Ctrl+W"));
    closeAct->setStatusTip(tr("Закрыть это окно"));
}

//изображаем новый треугольник
void MainWindow::drawTriangle()
{
    //включаем новый треугольник на экран opengl
    m_openglDrawerWidget->involvingTriangle();
}

//изображаем новую окружность
void MainWindow::drawCircle()
{
    //включаем новую окружность на экран opengl
    m_openglDrawerWidget->involvingCircle();
}

//изображаем новый прямоугольник
void MainWindow::drawRect()
{
    //включаем новый прямоугольник на экран opengl
    m_openglDrawerWidget->involvingRect();
}

//определяем действия с имеющимися фигурами на экране
void MainWindow::slotCreateActionsFiguresMenu(const std::string& figureName, FigureType figureType,  int countFigures)
{
    switch (figureType)
    {
        case Triangle:
            //определяем список действий по удалению каждого имеющегося треугольника
            defFiguresActions(figureName, figureType, countFigures, m_deleteTrianglesMenu, m_deleteTrianglesActsVector);
            break;
        case Circle:
            //определяем список действий по удалению каждой имеющейся окружности
            defFiguresActions(figureName, figureType, countFigures, m_deleteCirclesMenu, m_deleteCirclesActsVector);
            break;
        case Rect:
            //определяем список действий по удалению каждого имеющегося прямоугольника
            defFiguresActions(figureName, figureType, countFigures, m_deleteRectsMenu, m_deleteRectsActsVector);
            break;
        default:
            break;
    }
}

//формируем действия по удалению каждой фигуры на экране
void MainWindow::defFiguresActions(
    const std::string& figureName, FigureType figureType, int countFigures,
    QPointer<QMenu> deleteFiguresMenu, std::vector<QPointer<QAction>>& deleteFiguresActsVector
)
{
    int initFigureId = 0;
    if (deleteFiguresActsVector.size() >= countFigures)
    {
        //число фигур определенного типа меньше чем на предыдущем шаге (фигура определеного типа удалена)
        //(в этом случае меню действий по удалению каждой фигуры определенного типа figureType очищаем и создаем заново)
        deleteFiguresMenu->clear();
    }
    else
    {
        //число фигур определенного типа больше чем на предыдущем шаге (фигура определеного типа добавлена)
        //(в этом случае меню действий по удалению каждой фигуры определенного типа figureType дополняем)
        if (deleteFiguresActsVector.size() > 0) initFigureId = deleteFiguresActsVector.size();
    }

    //определяем число действий по количеству имеющихся фигур определенного типа figureType
    deleteFiguresActsVector.resize(countFigures);

    for (int count = initFigureId; count < countFigures; count++)
    {
        switch (figureType)
        {
            case Triangle:
                //можем удалить новый треугольник
                deleteFiguresActsVector[count] =
                deleteFiguresMenu->addAction(QString::fromStdString(figureName+std::to_string(count)), this, &MainWindow::deleteTriangle);
                break;
            case Circle:
                //можем удалить новую окружность
                deleteFiguresActsVector[count] =
                deleteFiguresMenu->addAction(QString::fromStdString(figureName+std::to_string(count)), this, &MainWindow::deleteCircle);
                break;
            case Rect:
                //можем удалить новый прямоугольник
                deleteFiguresActsVector[count] =
                deleteFiguresMenu->addAction(QString::fromStdString(figureName+std::to_string(count)), this, &MainWindow::deleteRect);
                break;
            default:
                break;
        }
        //фиксируем краткую информацию о конкретной фигуре типа figureType, которую можем удалить
        deleteFiguresActsVector[count]->setData(QString::fromStdString(figureName+std::to_string(count)));
        deleteFiguresActsVector[count]->setVisible(true);
    }
}

//удаляем выбранный треугольник
void MainWindow::deleteTriangle()
{
    if (const QAction *action = qobject_cast<const QAction *>(sender()))
    {
        //определяем основную информацию о удаляемом треугольнике (название и идентификатор)
        std::string triangleInfo = action->data().toString().toStdString();
        //убираем выбранный треугольник с экрана openGl и стираем всю информацию о его расположении из соответствующего хранилища
        m_openglDrawerWidget->deletingTriangle(triangleInfo);
    } 
}

//удаляем выбранную окружность
void MainWindow::deleteCircle()
{
    if (const QAction *action = qobject_cast<const QAction *>(sender()))
    {
        //определяем основную информацию о удаляемой окружности (название и идентификатор)
        std::string circleInfo = action->data().toString().toStdString();
        //убираем выбранную окружность с экрана openGl и стираем всю информацию о ее расположении из соответствующего хранилища
        m_openglDrawerWidget->deletingCircle(circleInfo);
    }     
}

//удаляем выбранный прямоугольник
void MainWindow::deleteRect()
{
    if (const QAction *action = qobject_cast<const QAction *>(sender()))
    {
        //определяем основную информацию о удаляемом прямоугольнике (название и идентификатор)
        std::string rectInfo = action->data().toString().toStdString();
        //убираем выбранный прямоугольник с экрана openGl и стираем всю информацию о его расположении из соответствующего хранилища
        m_openglDrawerWidget->deletingRect(rectInfo);
    } 
}
