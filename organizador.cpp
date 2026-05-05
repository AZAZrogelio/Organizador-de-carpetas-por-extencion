#include <iostream>
#include <filesystem>
#include <set>
#include <map>
#include <string>
#include <vector>
namespace fs = std::filesystem;
using namespace std;
class organizador {
private:
    fs::path carpeta;
    set<string> extenciones;
    map<string,int> conteo;
    bool recursivo ;
    bool solo_archivos;
public:
    organizador(string tu_ruta){
        carpeta=tu_ruta;
    }
    void analizar(bool recursivo1) {
        recursivo=recursivo1;
      if (recursivo) {
            for (const auto& archivo : fs::recursive_directory_iterator(carpeta)) {
                if (archivo.is_regular_file()) {
                    string ext = archivo.path().extension().string();

                    if (ext != "") {
                        ext = ext.substr(1);

                        // 🔹 limpieza mínima
                        size_t pos = ext.find('-');
                        if (pos != string::npos) {
                             ext = ext.substr(0, pos);
                        }

                        conteo[ext]++;
                  }
                }
            }
        } else {
            for (const auto& archivo : fs::directory_iterator(carpeta)) {
                if (archivo.is_regular_file()) {
                    string ext = archivo.path().extension().string();

                     if (ext != "") {
                        ext = ext.substr(1);

                    // 🔹 misma limpieza
                        size_t pos = ext.find('-');
                        if (pos != string::npos) {
                            ext = ext.substr(0, pos);
                        }

                        conteo[ext]++;
                    }
                }
            }
        }
    } 
    void organizar(bool recursivo1) {
    recursivo = recursivo1;

    vector<fs::path> archivos;

    // 🔹 FASE 1: recolectar archivos
    if (recursivo) {
        for (auto& archivo : fs::recursive_directory_iterator(carpeta)) {
            if (archivo.is_regular_file()) {
                archivos.push_back(archivo.path());
            }
        }
    } else {
        for (auto& archivo : fs::directory_iterator(carpeta)) {
            if (archivo.is_regular_file()) {
                archivos.push_back(archivo.path());
            }
        }
    }

    // 🔹 FASE 2: mover archivos
    for (auto& path_archivo : archivos) {

        string ext = path_archivo.extension().string();

        if (ext == "") continue;

        ext = ext.substr(1);

        size_t pos = ext.find('-');
        if (pos != string::npos) {
            ext = ext.substr(0, pos);
        }

        fs::path destino_carpeta = carpeta / ext;
        fs::path destino = destino_carpeta / path_archivo.filename();

        // evitar moverse a sí mismo
        if (path_archivo == destino) continue;

        // evitar sobrescribir
        if (fs::exists(destino)) {
            destino = destino_carpeta / ("copy_" + path_archivo.filename().string());
        }

        try {
            fs::rename(path_archivo, destino);
            cout << "Movido: " << path_archivo << " -> " << destino << endl;
        } catch (fs::filesystem_error& e) {
            cout << "Error al mover: " << e.what() << endl;
        }
    }
}
    void create_carpetas(bool recursivo1){
        recursivo=recursivo1;
        if (recursivo){
            for(auto& archivo: fs::recursive_directory_iterator(carpeta)){
                if (archivo.is_regular_file()){
                    string extencione = archivo.path().extension().string();
                    if (extencione!=""){
                        extencione=extencione.substr(1); // .tex 
                        size_t pos = extencione.find('-'); //.text-j 
                        if (pos != string::npos){
                            extencione = extencione.substr(0, pos);
                        }
                        fs::path ruta=carpeta/extencione;
                        if (fs::exists(ruta) && fs::is_directory(ruta)){
                            cout<<"existe la carpeta"<<endl;
                        }
                        else {
                            fs::create_directories(ruta);
                            cout<<"directorio creado"<<endl;
                        }
                    }
                }
            }
        }
        else {
        for(auto& archivo: fs::directory_iterator(carpeta)){
                if (archivo.is_regular_file()){
                    string extencione = archivo.path().extension().string();
                    if (extencione!=""){
                        extencione=extencione.substr(1);
                        size_t pos = extencione.find('-');
                        if (pos != string::npos){
                            extencione = extencione.substr(0, pos);
                        }
                        fs::path ruta=carpeta/extencione;
                        if (fs::exists(ruta) && fs::is_directory(ruta)){
                            cout<<"existe la carpeta"<<endl;
                        }
                        else {
                            fs::create_directories(ruta);
                            cout<<"directorio creado"<<endl;
                        }
                    }
                    else {
                    continue;
                    }
                }
            }
        }
        organizar(recursivo);
    }
    void mostrar() {
        for (auto& [ext, cant] : conteo) {
            cout << ext << " -> " << cant << endl;
        }
    }


};
int main() {
    organizador org("INTRODUCE LA RUTA A ORDENAR");

    cout << "Analizando archivos...\n";
    org.analizar(true);   // true = recursivo

    cout << "\nResultados:\n";
    org.mostrar();

    cout << "\nCreando carpetas...\n";
    org.create_carpetas(true);  // true = recursivo

    return 0;
}
