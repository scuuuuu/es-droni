#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

extern "C" int getDroneData(float* latitudine, float* longitudine, float* altitudine) {
    static int id = 0;

    *latitudine = 45.0f + id; 
    *longitudine = 11.0f + id;
    *altitudine = 100.0f + id * 10;

    int idCorrente = id;
    id = (id + 1) % 8;

    return idCorrente;
}
struct DatiDrone {
    float latitudine = 0.0f;
    float longitudine = 0.0f;
    float altitudine = 0.0f;
};
DatiDrone droni[8];
std::mutex mtx;
void threadScrittore() {
    while (true) {
        float lat, lon, alt;
        int id = getDroneData(&lat, &lon, &alt);

        if (id >= 0 && id < 8) {
            std::lock_guard<std::mutex> lock(mtx);
            droni[id].latitudine = lat;
            droni[id].longitudine = lon;
            droni[id].altitudine = alt;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
void threadLettore(int id) {
    while (true) {
        DatiDrone copia;

        {
            std::lock_guard<std::mutex> lock(mtx);
            copia = droni[id];
        }
        std::cout << "Drone " << id  << " -> lat: " << copia.latitudine<< ", lon: " << copia.longitudine<< ", alt: " << copia.altitudine            << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    std::thread scrittore(threadScrittore);

    std::thread lettori[8];
    for (int i = 0; i < 8; i++) {
        lettori[i] = std::thread(threadLettore, i);
    }
    scrittore.join();
    for (int i = 0; i < 8; i++) lettori[i].join();
    return 0;
}
