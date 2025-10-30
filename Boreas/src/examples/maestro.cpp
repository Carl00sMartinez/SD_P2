//make -f Mi_Makefile NOMBRE_PROGRAMA=mi_ejemplo
//1 punto: A ×12, E ×12, I ×6, L ×4, N ×5, O ×9, R ×5, S ×6, T ×4, U ×5
//2 puntos: D ×5, G ×2
//3 puntos: B ×2, C ×4, M ×2, P ×2
//4 puntos: F ×1, H ×2, V ×1, Y ×1
//5 puntos: Ch×1, Q ×1
//8 puntos: J ×1, LL ×1, Ñ ×1, RR ×1, X ×1
//10 puntos: Z ×1
//numero de letra t

#include "../../lib/LindaDriver/LindaDriver.hpp"
#include <cstring>

#define MAX 10

using namespace std;

//-----------------------------------------------------
int main(int argc, char *argv[]) {
  if (argc < 2) {
    cerr << "Start as:" << endl;
    cerr << "  xample <IP_LS> <Port_LS>" << endl;
    cerr << "      <IP_LS>: Linda server IP address" << endl;
    cerr << "      <Port_LS>: Linda server listen port" << endl;
    return 1;
  }

  // invoke LindaDriver and connect to the server
  LD LindaDriver(argv[1], argv[2]);
  // Connected to server

  cout << "Connected successfully to Linda server" << endl;

//recibir 10 letras: TCAZRESEMI
	char letras[11] = "TCAZRESEMI";


//meter("calcular", !PARAR)
	Tuple parar("calcular","PARAR","PARAR");
	LindaDriver.OUT(parar);

/////////////////////////////////////////////
//Para tamaño <- 1 hasta 20 hacer
	for(int i=MAX;i>=1;i--){
	//meter("calcular", !letras, !tamaño maximo a usar)
		Tuple tarea("calcular", letras, to_string(i));
		LindaDriver.OUT(tarea);
//FinPara
	}

//mejorScore <- 0
	int mejorScore = 0;

	cerr << "Esperare a que se calculen los resultados..." << endl;

//Para i <- 1 hasta 20 Hacer
	for(int i=MAX; i>=1; i--){
	//sacar("score", ¡palabra, ¡valor)
		Tuple patron("score", "?X", "?X");
		Tuple resultado = LindaDriver.IN(patron);
		cout << "\n Resultado: " << resultado.to_string() << endl;
	//Si valor > mejorScore
		int valor = stoi(resultado.get(3));
		if (valor>mejorScore){
		//mejorScore <- valor
			mejorScore = valor;
	//FinSi
		}
//FinPara
	}
	cout << "\n El mejor puntaje es: " << mejorScore << endl;
/////////////////////////////////////////////

	LindaDriver.STOP();

	return 0;
}
