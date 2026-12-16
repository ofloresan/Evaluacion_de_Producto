#ifndef AGENDA_H
#define AGENDA_H

#include "Cita.h"
#include <vector>

using namespace std;

class Agenda {
private:
    int idAgenda;
    vector<Cita> citas;

public:
    Agenda();
    explicit Agenda(int idAgenda);

    bool agregarCita(const Cita& cita);
    bool eliminarCita(int codigo);
    Cita* buscarCita(int codigo);
    const Cita* buscarCita(int codigo) const;
    bool cambiarEstadoCita(int codigo, const string& estado);
    void listarCitas() const;
    void ordenarPorFecha();

    const vector<Cita>& getCitas() const;
    void limpiar();
};

#endif
