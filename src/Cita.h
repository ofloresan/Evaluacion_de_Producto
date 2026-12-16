#ifndef CITA_H
#define CITA_H

#include <iostream>
#include <string>

using namespace std;

class Cita {
private:
    int codigo;
    int pacienteId;
    int profesionalId;
    string fecha;
    string hora;
    string motivo;
    string estado;

public:
    Cita();
    Cita(int codigo, int pacienteId, int profesionalId,
         const string& fecha, const string& hora,
         const string& motivo, const string& estado);

    int getCodigo() const;
    int getPacienteId() const;
    int getProfesionalId() const;
    string getFecha() const;
    string getHora() const;
    string getMotivo() const;
    string getEstado() const;

    void cambiarEstado(const string& nuevoEstado);
    void mostrarCita() const;

    friend ostream& operator<<(ostream& salida, const Cita& cita);
};

#endif
