#ifndef TREM_H
#define TREM_H

#include <QThread>
#include <QMutex>
#include <atomic> // uso do atomic para a velocidade 
#include <vector>

//um mutex para cada região crítica (1=AB 2=AC 3=BC 4=BD 5=BE 6=CE 7=CF 8=DE 9=EF)
extern QMutex mutex_AB;
extern QMutex mutex_AC;
extern QMutex mutex_BC;
extern QMutex mutex_BD;
extern QMutex mutex_BE;
extern QMutex mutex_CE;
extern QMutex mutex_CF;
extern QMutex mutex_DE;
extern QMutex mutex_EF;

/*
 * Classe Trem herda QThread
 * Classe Trem passa a ser uma thread.
 * A função START inicializa a thread. Após inicializada, a thread irá executar a função RUN.
 * Para parar a execução da função RUN da thread, basta executar a função requestInterruption.
 *
*/
class Trem: public QThread{
 Q_OBJECT
public:
    Trem(int,int,int);  // construtor
    void run();         // função a ser executada pela thread
    void setVelocidade(int);    // usado pelos sliders, eles chamam a função (0 = parado, 200 = máxima)

// Cria um sinal
signals:
    void updateGUI(int,int,int);

private:
   void travar(QMutex &m);      // trava uma região crítica (espera até conseguir)
   void soltar(QMutex &m);      // libera uma região crítica (só se o trem travar)
   void soltarTodos();          // libera tudo que o trem ainda segura ao encerrar

   int x;           //posição X do trem na tela
   int y;           //posição Y do trem na tela
   int ID;          //ID do trem
   std::atomic<int> velocidade;     //Velocidade (valor do slider, 0 a 200). atomic: porque a interface escreve e a thread le
   std::vector<QMutex*> mantidos;   //regiões críticas que o trem está segurando
};

#endif // TREM_H
