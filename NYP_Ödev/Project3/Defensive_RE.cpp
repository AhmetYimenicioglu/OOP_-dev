#include <iostream>
#include <vector>
#include <windows.h> // WinAPI fonksiyonları için gerekli

using namespace std;

// --- 1. ARAYÜZ (INTERFACE) ---
class IDefenseStrategy {
public:
    virtual bool isCompromised() = 0;
    virtual string getStrategyName() const = 0;
    virtual ~IDefenseStrategy() {}
};

// --- 2. SAVUNMA STRATEJİLERİ ---

// Strateji 1: Windows API ile Debugger Kontrolü
class ApiCheckStrategy : public IDefenseStrategy {
public:
    bool isCompromised() override {
        // İşletim sistemi seviyesinde debugger kontrolü
        return IsDebuggerPresent();
    }
    string getStrategyName() const override { return "API Check (IsDebuggerPresent)"; }
};

// Strateji 2: Zamanlama (Timing) Kontrolü
// Debugger programı adımlarken (step-over) kod normalden çok yavaş çalışır. Bunu tespit eder.
class TimingCheckStrategy : public IDefenseStrategy {
public:
    bool isCompromised() override {
        DWORD start = GetTickCount(); // Basit zaman damgası

        // Zaman geçirmek için sahte bir döngü
        volatile int dummy = 0;
        for (int i = 0; i < 100000; ++i) {
            dummy += i;
        }

        DWORD end = GetTickCount();

        // Eğer bu işlem 100 milisaniyeden uzun sürdüyse, birisi kodu manuel olarak adımlıyor (debug) demektir.
        if ((end - start) > 100) {
            return true;
        }
        return false;
    }
    string getStrategyName() const override { return "Timing Check (Execution Delay)"; }
};

// --- 3. YÖNETİCİ SINIF (SECURITY SHIELD) ---
class SecurityShield {
    vector<IDefenseStrategy*> defenses;
public:
    void addDefense(IDefenseStrategy* defense) {
        defenses.push_back(defense);
    }

    void enforceDefenses() {
        cout << "[*] Savunma sistemleri kontrol ediliyor..." << endl;
        for (auto def : defenses) {
            if (def->isCompromised()) {
                cout << "[!] TEHLIKE: Tersine Muhendislik Saptandi!" << endl;
                cout << "[!] Yakalayan Modul: " << def->getStrategyName() << endl;
                cout << "[!] Kendi kendini imha protokolu baslatiliyor..." << endl;
                exit(-1); // Programı zorla kapat
            }
        }
        cout << "[+] Sistem guvenli, yetkisiz gozlem saptanmadi." << endl;
    }

    ~SecurityShield() {
        for (auto def : defenses) {
            delete def;
        }
    }
};

// --- 4. MAIN FONKSİYONU ---
int main() {
    SecurityShield shield;

    // Savunma stratejilerini sisteme ekle
    shield.addDefense(new ApiCheckStrategy());
    shield.addDefense(new TimingCheckStrategy());

    cout << "=== DEFENSIVE REVERSE ENGINEERING MODULU ===" << endl;

    // Uygulama başlamadan önce kalkanı çalıştır
    shield.enforceDefenses();

    cout << "--------------------------------------------" << endl;
    cout << "Gizli ve kritik algoritmalar calistiriliyor..." << endl;
    cout << "Sistem normal isleyisine devam ediyor." << endl;

    system("pause");
    return 0;
}