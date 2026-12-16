class ArchivoCitas {
private:
    string nombreArchivo = "citas.txt";

public:
    void guardarDatos(const Agenda& agenda) {
        ofstream archivo(nombreArchivo);

        if (!archivo.is_open()) {
            cout << "\nNo se guardó el archivo.\n";
            return;
        }

        const vector<Cita>& lista = agenda.getCitas();

        for (int i = 0; i < lista.size(); i++) {
            archivo << lista[i] << endl;
        }

        archivo.close();

        cout << "\nDatos guardados correctamente.\n";
    }

    void cargarDatos(Agenda& agenda) {
        ifstream archivo(nombreArchivo);

        if (!archivo.is_open()) {
            cout << "\nNo existe un archivo guardado.\n";
            return;
        }

        int codigo;
        string fecha, hora, motivo, estado;

        while (archivo >> codigo >> fecha >> hora >> motivo >> estado) {
            Cita nuevaCita(codigo, fecha, hora, motivo, estado);
            agenda.agregarCita(nuevaCita);
        }

        archivo.close();

        cout << "\nDatos cargados correctamente.\n";
    }

    void actualizarArchivo(const Agenda& agenda) {
        guardarDatos(agenda);
    }

    void generarReporte(const Agenda& agenda) {
        ofstream archivo("reporte.txt");

        if (!archivo.is_open()) {
            cout << "\nNo se genero el reporte.\n";
            return;
        }

        const vector<Cita>& lista = agenda.getCitas();

        archivo << "Reporte de citas \n";

        for (int i = 0; i < lista.size(); i++) {
            archivo << lista[i] << endl;
        }

        archivo.close();

        cout << "\nReporte generado correctamente.\n";
    }
};