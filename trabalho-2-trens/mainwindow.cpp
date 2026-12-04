#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Cria os trens com seu (ID, posição X, posição Y)
    trem1 = new Trem(1,320,120);
    trem2 = new Trem(2,160,300);
    trem3 = new Trem(3,480,300);
    trem4 = new Trem(4, 80,420);
    trem5 = new Trem(5,320,480);
    trem6 = new Trem(6,560,420);

    /*
     * Conecta o sinal UPDATEGUI à função UPDATEINTERFACE.
     * Ou seja, sempre que o sinal UPDATEGUI foi chamado, será executada a função UPDATEINTERFACE.
     * Os 3 parâmetros INT do sinal serão utilizados na função.
     * Trem1 a Trem6 são os objetos que podem chamar o sinal. Se um outro objeto chamar o
     * sinal UPDATEGUI, não haverá execução da função UPDATEINTERFACE
     */
    connect(trem1,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem2,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem3,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem4,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem5,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem6,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));

    //Identificação/letras ao lado dos sliders (A a F e M = mestre)
    const char *nomes[7] = {"A","B","C","D","E","F","M"};
    const char *cores[7] = {"green","cyan","purple","orange","blue","pink","red"};
    for(int i = 0; i < 7; i++){
        QLabel *l = new QLabel(nomes[i], ui->centralWidget);
        l->setGeometry(615, 160 + 40*i, 20, 20);
        l->setStyleSheet(QString("font-weight: bold; color: %1; font-size: 14px;").arg(cores[i]));
        l->show();
    }

    //Velocidade inicial de todos os trens, podendo ser alterado nos sliders
    ui->horizontalSlider_Todos->setValue(100);
    ui->horizontalSlider_A->setValue(100);
    ui->horizontalSlider_B->setValue(100);
    ui->horizontalSlider_C->setValue(100);
    ui->horizontalSlider_D->setValue(100);
    ui->horizontalSlider_E->setValue(100);
    ui->horizontalSlider_F->setValue(100);

    //Os trens começam a se mover automaticamente na abertura
    trem1->start();
    trem2->start();
    trem3->start();
    trem4->start();
    trem5->start();
    trem6->start();
}

//Função que será executada quando o sinal UPDATEGUI for lançado
void MainWindow::updateInterface(int id, int x, int y){

    ////Atualiza a posição do objeto da tela (quadrado/tremm) do trem1 até o trem6
    switch(id){
    case 1: 
        ui->label_tremA->setGeometry(x,y,17,17);
        break;
    case 2: 
        ui->label_tremB->setGeometry(x,y,17,17);
        break;
    case 3:
        ui->label_tremC->setGeometry(x,y,17,17);
        break;
    case 4:
        ui->label_tremD->setGeometry(x,y,17,17);
        break;
    case 5:
        ui->label_tremE->setGeometry(x,y,17,17);
        break;
    case 6:
        ui->label_tremF->setGeometry(x,y,17,17);
        break;
    default:
        break;
    }
}

MainWindow::~MainWindow()
{
    // Pede para os trens encerrarem a espera terminar antes de apagar eles
    trem1->requestInterruption();
    trem2->requestInterruption();
    trem3->requestInterruption();
    trem4->requestInterruption();
    trem5->requestInterruption();
    trem6->requestInterruption();
    trem1->wait();
    trem2->wait();
    trem3->wait();
    trem4->wait();
    trem5->wait();
    trem6->wait();
    delete trem1;
    delete trem2;
    delete trem3;
    delete trem4;
    delete trem5;
    delete trem6;
    delete ui;
}


// aqui são os sliders individuais para mudar a velocidade só de um trem especifico
void MainWindow::on_horizontalSlider_A_valueChanged(int value)
{
    trem1->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_B_valueChanged(int value)
{
    trem2->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_C_valueChanged(int value)
{
    trem3->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_D_valueChanged(int value)
{
    trem4->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_E_valueChanged(int value)
{
    trem5->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_F_valueChanged(int value)
{
    trem6->setVelocidade(value);
}

// aqui é o slider mestre (M) que muda a velocidade de todos os sliders individuais

void MainWindow::on_horizontalSlider_Todos_valueChanged(int value)
{
    ui->horizontalSlider_A->setValue(value);
    ui->horizontalSlider_B->setValue(value);
    ui->horizontalSlider_C->setValue(value);
    ui->horizontalSlider_D->setValue(value);
    ui->horizontalSlider_E->setValue(value);
    ui->horizontalSlider_F->setValue(value);
}
