#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "trem.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


public slots:
    void updateInterface(int,int,int);

private slots:
    //Sliders de velocidade (ligados pelo nome)
    void on_horizontalSlider_A_valueChanged(int value);
    void on_horizontalSlider_B_valueChanged(int value);
    void on_horizontalSlider_C_valueChanged(int value);
    void on_horizontalSlider_D_valueChanged(int value);
    void on_horizontalSlider_E_valueChanged(int value);
    void on_horizontalSlider_F_valueChanged(int value);
    void on_horizontalSlider_Todos_valueChanged(int value);

private:
    Ui::MainWindow *ui;

    //Cria os objetos trens
    Trem *trem1;
    Trem *trem2;
    Trem *trem3;
    Trem *trem4;
    Trem *trem5;
    Trem *trem6;
};

#endif // MAINWINDOW_H
