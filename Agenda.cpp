#include "Agenda.h"
#include <algorithm>
#include <iostream>

using namespace std;

Agenda::Agenda() : idAgenda(1) {}
Agenda::Agenda(int idAgenda) : idAgenda(idAgenda) {}

bool Agenda::agregarCita(const Cita& cita) {
    if (buscarCita(cita.getCodigo()) != 0) return false;
    citas.push_back(cita);
    return true;
}

bool Agenda::eliminarCita(int codigo) {
    for (vector<Cita>::iterator it = citas.begin(); it != citas.end(); ++it) {
        if (it->getCodigo() == codigo) {
            citas.erase(it);
            return true;
        }
    }
    return false;
}

Cita* Agenda::buscarCita(int codigo) {
    for (size_t i = 0; i < citas.size(); ++i)
        if (citas[i].getCodigo() == codigo) return &citas[i];
    return 0;
}

const Cita* Agenda::buscarCita(int codigo) const {
    for (size_t i = 0; i < citas.size(); ++i)
        if (citas[i].getCodigo() == codigo) return &citas[i];
    return 0;
}

bool Agenda::cambiarEstadoCita(int codigo, const string& estado) {
    Cita* cita = buscarCita(codigo);
    if (cita == 0) return false;
    cita->cambiarEstado(estado);
    return true;
}

void Agenda::listarCitas() const {
    if (citas.empty()) {
        cout << "No hay citas registradas.\n";
        return;
    }
    for (size_t i = 0; i < citas.size(); ++i)
        cout << citas[i] << '\n';
}

void Agenda::ordenarPorFecha() {
    sort(citas.begin(), citas.end(),
        [](const Cita& a, const Cita& b) {
            if (a.getFecha() == b.getFecha()) return a.getHora() < b.getHora();
            return a.getFecha() < b.getFecha();
        });
}

const vector<Cita>& Agenda::getCitas() const { return citas; }
void Agenda::limpiar() { citas.clear(); }
