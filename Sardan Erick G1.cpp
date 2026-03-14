//Grupo 1
//Laboratorio 00
// Sardan Salazar Erick Rodrigo
//Juego de 3 en raya utilizando programacion orientada a objetos en C++

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Jugador { // Clase, Plantilla para crear objetos jugador
private: //Privada, ENCAPSULACION POO: Solo accesible dentro de la clase
    string nombre; //Nombre del jugador
    char simbolo;  //El simbolo que se usara en la partida ya sea X u O
public: //Publico, INTERFAZ PÚBLICA: Métodos accesibles desde fuera
    Jugador(string nombreJugador, char simboloJugador) : nombre(nombreJugador), simbolo(simboloJugador) {}  //CONSTRUCTOR
    string obtenerNombre() const { return nombre; }  //METODOs GETTER
    char obtenerSimbolo() const { return simbolo; }
};

class Tablero { // CLASE Cerebro del juego
private: // PROPIEDAD PRIVADA PRINCIPAL
    vector<vector<char>> rejilla; //Matriz 3x3 
public: 
    Tablero() {  // CONSTRUCTOR Inicializa tablero vacío
        rejilla = vector<vector<char>>(3, vector<char>(3, ' ')); // LLena el 3x3 del tablero con los espacios
    }

    bool realizarMovimiento(int fila, int columna, char simbolo) {
        if (fila < 0 || fila >= 3 || columna < 0 || columna >= 3 || rejilla[fila][columna] != ' ') {
            return false; //Advierte de los movimientos invalidos, ya que no se cumple con las reglas, ya sea por la superposicion o esta fuera de los rangos(0,1 o 2)
        }
        rejilla[fila][columna] = simbolo; //Coloca el simbolo en el lugar elegido por el jugador, siempre y cuando cumplas con la condicion, es decir las reglas
        return true;
    }

    bool hayGanador(char simbolo) const { //Identifica si existe un ganador, ya sea por filas, columnas, o diagonales
        // Filas
        for (int i = 0; i < 3; ++i) {
            if (rejilla[i][0] == simbolo && rejilla[i][1] == simbolo && rejilla[i][2] == simbolo) return true;
        }
        // Columnas
        for (int i = 0; i < 3; ++i) {
            if (rejilla[0][i] == simbolo && rejilla[1][i] == simbolo && rejilla[2][i] == simbolo) return true;
        }
        // Diagonales
        if (rejilla[0][0] == simbolo && rejilla[1][1] == simbolo && rejilla[2][2] == simbolo) return true;
        if (rejilla[0][2] == simbolo && rejilla[1][1] == simbolo && rejilla[2][0] == simbolo) return true;
        return false;
    }
    
	bool estaCompleto() const { //Recorre  todo el tablero, en filas y columnas para verificar si hay espacios vacios, si encuentra uno devuelve false, lo que indica que el tablero no esta completo y si no encuentra ninguno, devuelve true, lo que indica que el tablero esta completo
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (rejilla[i][j] == ' ') return false;
            }
        }
        return true;
    }

    void mostrar() const {
        cout << "\n";
        cout << "     0   1   2\n";
		cout << "   +---+---+---+\n"; //Imprime el tablero con bordes y numeracion para facilitar la seleccion de filas y columnas por parte de los jugadores, ademas de mostrar el estado actual del tablero despues de cada movimiento
        for (int i = 0; i < 3; ++i) {
            cout << " " << i << " | ";
            for (int j = 0; j < 3; ++j) {
                if (rejilla[i][j] == ' ') {
                    cout << "  ";
                }
                else {
                    cout << " " << rejilla[i][j] << " ";
                }
                if (j < 2) cout << "|";
            }
            cout << " |\n";
            cout << "   +---+---+---+\n";
        }
        cout << "\n";
    }
};

int main() {  //Muestra las reglas del juego para que los jugadores puedan entender como se juega antes de iniciar la partida.
    string nombreJugador1, nombreJugador2;
    char simboloJugador1, simboloJugador2;

    cout << "    TRES EN RAYA - JUEGO POO\n";
    cout << "================================\n";
    cout << "             REGLAS:\n";
	cout << "1. Juegan 2 jugadores: Uno con 'X' y otro con 'O', los cuales eligen \n  el simbolo antes de iniciar la partida.\n";
	cout << "2. El objetivo es alinear 3 simbolos seguidos ya sea de manera horizontal, \n  vertical o diagonal.\n";
	cout << "3. El tablero es de 3x3, con filas y columnas numeradas del 0 al 2, los cuales \n  deben ser llenados por un simbolo, sin sobreponer un simbolo en un lugar ya llenado por otro simbolo.\n";
	cout << "4. El juego termina cuando un jugador gana o el tablero se llena (empate).\n\n";
    

	cout << "Jugador 1 - Nombre: "; //Pide el nombre y simbolo de cada jugador.
    getline(cin, nombreJugador1);
    cout << "Jugador 1 - Simbolo (X/O): ";
    cin >> simboloJugador1;
    cin.ignore();

    cout << "Jugador 2 - Nombre: ";
    getline(cin, nombreJugador2);
    cout << "Jugador 2 - Simbolo (X/O): ";
    cin >> simboloJugador2;
    cin.ignore();

    Jugador jugadorUno(nombreJugador1, simboloJugador1);  //Objetos
    Jugador jugadorDos(nombreJugador2, simboloJugador2);
    Tablero tableroJuego;
    char simboloTurno = simboloJugador1;
    int fila, columna;

    cout << "\n¡INICIAMOS EL JUEGO!\n";
    cout << "Ingresa: FILA COLUMNA (0, 1 o 2)\n\n";

    while (true) {
        tableroJuego.mostrar(); 

        cout << "Turno: " << (simboloTurno == simboloJugador1 ? jugadorUno.obtenerNombre() : jugadorDos.obtenerNombre()) //Usa metodo de objeto
            << " [" << simboloTurno << "] -> ";
        cout << "Fila Columna (0-2): ";
        cin >> fila >> columna;
        cin.ignore();

        if (fila < 0 || fila > 2 || columna < 0 || columna > 2) {
			cout << "\n ERROR: Solo 0, 1, 2 permitidos\n\n"; //Verifica que las entradas de fila y columna sean validas, es decir, que esten dentro del rango permitido (0, 1 o 2), si no lo son, muestra un mensaje de error y solicita nuevamente la entrada, sin cambiar el turno del jugador.
            continue;
        }

        Jugador& jugadorActual = (simboloTurno == simboloJugador1 ? jugadorUno : jugadorDos);

        if (tableroJuego.realizarMovimiento(fila, columna, simboloTurno)) { //Muestra el tablero actualizado despues de realizar un movimiento, ademas de verificar el estado de la partida(ganador o empate)
            if (tableroJuego.hayGanador(simboloTurno)) {
                tableroJuego.mostrar(); //Objeto llama al metodo
                cout << "\n¡" << jugadorActual.obtenerNombre() << " GANA!\n"; //Verifica si el movimiento realizado por el jugador actual ha resultado en una victoria. 
                break;
            }
                if (tableroJuego.estaCompleto()) {  //Verifica si el tablero esta completo, lo que indicaria un empate, ya que no hay mas movimientos posibles y no se ha declarado un ganador.
                tableroJuego.mostrar();
                cout << "\n ¡EMPATE!\n";
                break; 
            }
            simboloTurno = (simboloTurno == simboloJugador1) ? simboloJugador2 : simboloJugador1;
        }
        else { //Verifica si la posicion esta ocupada
            cout << "\n Posicion OCUPADA. Elige otra.\n\n";
        }
    }

	cout << "\n¡Fin del juego! Gracias por jugar.\n"; //Mensaje de despedida al finalizar la partida, agradeciendo a los jugadores por participar en el juego.
    return 0;
}
