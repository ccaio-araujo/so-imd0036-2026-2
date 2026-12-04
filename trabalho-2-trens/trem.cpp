#include "trem.h"
#include <QtCore>
#include <algorithm>

// um mutex pra cada parte que dois trens podem cruzar
QMutex mutex_AB;
QMutex mutex_AC;
QMutex mutex_BC;
QMutex mutex_BD;
QMutex mutex_BE;
QMutex mutex_CE;
QMutex mutex_CF;
QMutex mutex_DE;
QMutex mutex_EF;

// como é evitado a colisão, o trem trava uma região antes de entrar e solta depos de sair,
// o quadrado/trem tem 17 pixels, então a trava é 20 pixels
// nos cantos o trem segura duas regioes, ai ninguem passa no mesmo ponto
// pra nao travar os mutexes, eles seguem uma ordem de "prioridade"

//Construtor
Trem::Trem(int ID, int x, int y){
    this->ID = ID;
    this->x = x;
    this->y = y;
    velocidade = 100;
}
// para setar a velocidade do trem
void Trem::setVelocidade(int v){
    velocidade = v;
}

// tenta travar a cada 50 ms
void Trem::travar(QMutex &m){
    while(!isInterruptionRequested()){
        if(m.tryLock(50)){
            mantidos.push_back(&m);
            return;
        }
    }
}

//Só destrava se o trem realmente travou antes
void Trem::soltar(QMutex &m){
    auto it = std::find(mantidos.begin(), mantidos.end(), &m);
    if(it != mantidos.end()){
        mantidos.erase(it);
        m.unlock();
    }
}

void Trem::soltarTodos(){
    for(QMutex *m : mantidos)
        m->unlock();
    mantidos.clear();
}

//Função a ser executada após executar trem->START
void Trem::run(){
    while(!isInterruptionRequested()){
        if(velocidade == 0){        //velocidade mínima 0, o trem para
            msleep(50);
            continue;
        }

        //Todos os trens andam no sentido anti-horário, 5 px por passo
        switch(ID){
        case 1:     //Trem 1 (A)
            if (y == 120 && x > 160)
                x-=5;
            else if (x == 160 && y < 240)
                y+=5;
            else if (y == 240 && x < 480)
                x+=5;
            else
                y-=5;

            if (x == 160 && y == 220) travar(mutex_AB);
            if (x == 300 && y == 240) travar(mutex_AC);
            if (x == 340 && y == 240) soltar(mutex_AB);
            if (x == 480 && y == 220) soltar(mutex_AC);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        case 2: //Trem 2 (B)
            if (y == 240 && x > 160)
                x-=5;
            else if (x == 160 && y < 360)
                y+=5;
            else if (y == 360 && x < 320)
                x+=5;
            else
                y-=5;

            if (x == 160 && y == 340){ travar(mutex_BE); travar(mutex_BD); }
            if (x == 260 && y == 360) soltar(mutex_BD);
            if (x == 300 && y == 360){ travar(mutex_AB); travar(mutex_BC); }
            if (x == 320 && y == 340) soltar(mutex_BE);
            if (x == 300 && y == 240) soltar(mutex_BC);
            if (x == 160 && y == 260) soltar(mutex_AB);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        case 3: //Trem 3 (C)
            if (y == 240 && x > 320)
                x-=5;
            else if (x == 320 && y < 360)
                y+=5;
            else if (y == 360 && x < 480)
                x+=5;
            else
                y-=5;

            if (x == 480 && y == 260) travar(mutex_AC);
            if (x == 340 && y == 240) travar(mutex_BC);
            if (x == 320 && y == 260) soltar(mutex_AC);
            if (x == 320 && y == 340) travar(mutex_CE);
            if (x == 340 && y == 360) soltar(mutex_BC);
            if (x == 380 && y == 360) travar(mutex_CF);
            if (x == 420 && y == 360) soltar(mutex_CE);
            if (x == 480 && y == 340) soltar(mutex_CF);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        case 4: //Trem 4 (D)
            if (y == 360 && x > 80)
                x-=5;
            else if (x == 80 && y < 480)
                y+=5;
            else if (y == 480 && x < 240)
                x+=5;
            else
                y-=5;

            if (x == 220 && y == 480) travar(mutex_DE);
            if (x == 240 && y == 380) travar(mutex_BD);
            if (x == 220 && y == 360) soltar(mutex_DE);
            if (x == 140 && y == 360) soltar(mutex_BD);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        case 5: //Trem 5 (E)
            if (y == 360 && x > 240)
                x-=5;
            else if (x == 240 && y < 480)
                y+=5;
            else if (y == 480 && x < 400)
                x+=5;
            else
                y-=5;

            if (x == 380 && y == 480) travar(mutex_EF);
            if (x == 400 && y == 380){ travar(mutex_BE); travar(mutex_CE); }
            if (x == 380 && y == 360) soltar(mutex_EF);
            if (x == 300 && y == 360) soltar(mutex_CE);
            if (x == 260 && y == 360) travar(mutex_DE);
            if (x == 240 && y == 380) soltar(mutex_BE);
            if (x == 260 && y == 480) soltar(mutex_DE);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        case 6: //Trem 6 (F)
            if (y == 360 && x > 400)
                x-=5;
            else if (x == 400 && y < 480)
                y+=5;
            else if (y == 480 && x < 560)
                x+=5;
            else
                y-=5;

            if (x == 500 && y == 360){ travar(mutex_EF); travar(mutex_CF); }
            if (x == 400 && y == 380) soltar(mutex_CF);
            if (x == 420 && y == 480) soltar(mutex_EF);
            emit updateGUI(ID, x,y);    //Emite um sinal
            break;
        default:
            break;
        }
        msleep(201 - velocidade);   //velocidade 1 -> 200 ms por passo; 200 -> 1 ms por passo
    }
    soltarTodos();
}
