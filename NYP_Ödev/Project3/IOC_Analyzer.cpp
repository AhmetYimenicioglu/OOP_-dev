#include <iostream>
#include <vector>
#include <string>

using namespace std;

// --- 1. ARAYÜZ (INTERFACE) ---
class IIndicator {
public:
    virtual bool check(const string& data) = 0;
    virtual void report() const = 0;
    virtual string getType() const = 0;
    virtual ~IIndicator() {}
};

// --- 2. ALT SINIFLAR (INHERITANCE & POLYMORPHISM) ---

// Dosya Özeti (Hash) Kontrolü
class HashIndicator : public IIndicator {
    string maliciousHash = "e99a18c428cb38d5f260853678922e03"; // Örnek zararlı MD5
public:
    bool check(const string& data) override {
        return data == maliciousHash;
    }
    void report() const override {
        cout << "[KRITIK] Zararli dosya (Hash) tespit edildi!" << endl;
    }
    string getType() const override { return "Hash Analizi"; }
};

// IP Adresi Kontrolü
class IpIndicator : public IIndicator {
    string maliciousIP = "192.168.1.50";
public:
    bool check(const string& data) override {
        return data == maliciousIP;
    }
    void report() const override {
        cout << "[UYARI] Supheli ag baglantisi (IP) saptandi!" << endl;
    }
    string getType() const override { return "IP Analizi"; }
};

// --- 3. YÖNETİCİ SINIF (ENCAPSULATION) ---
class IocScanner {
    vector<IIndicator*> database;
public:
    // Sisteme yeni IOC kuralları ekler
    void addIndicator(IIndicator* indicator) {
        database.push_back(indicator);
    }

    // Gelen veriyi tüm kurallardan geçirir
    void scan(const string& input) {
        cout << "Taranan Veri: " << input << endl;
        bool found = false;

        for (auto ind : database) {
            if (ind->check(input)) {
                cout << ">> " << ind->getType() << " tetiklendi." << endl;
                ind->report();
                found = true;
            }
        }

        if (!found) {
            cout << "[OK] Tehdit bulunamadi." << endl;
        }
        cout << "-----------------------------------" << endl;
    }

    // Bellek temizliği
    ~IocScanner() {
        for (auto ind : database) {
            delete ind;
        }
    }
};

// --- 4. MAIN FONKSİYONU ---
int main() {
    IocScanner scanner;

    // Sisteme analiz kurallarını yüklüyoruz
    scanner.addIndicator(new HashIndicator());
    scanner.addIndicator(new IpIndicator());

    cout << "=== IOC ANALIZ SISTEMI BASLATILDI ===" << endl;

    // Test Senaryoları
    scanner.scan("10.0.0.5"); // Temiz IP
    scanner.scan("192.168.1.50"); // Zararlı IP
    scanner.scan("e99a18c428cb38d5f260853678922e03"); // Zararlı Hash

    system("pause");
    return 0;
}