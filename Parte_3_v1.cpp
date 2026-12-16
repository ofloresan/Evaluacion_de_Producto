class Agenda {
private:
    int idAgenda;
    vector<Cita> citas;

public:
    Agenda() {
        idAgenda = 1;
    }

    void agregarCita(Cita nuevaCita) {
        citas.push_back(nuevaCita);
        cout << "\nCita agregada correctamente.\n";
    }

    void eliminarCita(int codigo) {
        for (int i = 0; i < citas.size(); i++) {
            if (citas[i].getCodigo() == codigo) {
                citas.erase(citas.begin() + i);
                cout << "\nCita eliminada correctamente.\n";
                return;
            }
        }

        cout << "\nNo se encontro la cita.\n";
    }

    void listarCitas() const {
        if (citas.empty()) {
            cout << "\nNo hay citas registradas.\n";
            return;
        }

        for (int i = 0; i < citas.size(); i++) {
            citas[i].mostrarCita();
            cout << "\n";
        }
    }

    void buscarCita(int codigo) const {
        for (int i = 0; i < citas.size(); i++) {
            if (citas[i].getCodigo() == codigo) {
                citas[i].mostrarCita();
                return;
            }
        }

        cout << "\nNo se encontro la cita.\n";
    }

    const vector<Cita>& getCitas() const {
        return citas;
    }
};