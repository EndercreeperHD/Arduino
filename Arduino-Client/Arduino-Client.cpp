#include "Socket.hpp"
#include <iostream>
#include <string>

using namespace std;

constexpr int SERVER_PORT = 10000;		// Konstante für den Server-Port - zentraler Ort fuer die Port-Nummer
constexpr auto SERVER_IP = "192.168.178.191";  // Konstante für den IP-Adresse
unsigned char SOH = 0x01;// STart of Header
unsigned char STX = 0x02;// Start of Text
unsigned char ETX = 0x03;// End of Text
unsigned char EOT = 0x04;// End of Transmission

int main()
{
	while (1) {
		string str;
		string senden;
		string empfangen;
		Socket work(SERVER_IP, SERVER_PORT);

		cout << "\nverbinde mit " << SERVER_IP << "\n\n";
		cout << "warte auf Verbindung\n";

		while (work.connect()) {
			Sleep(400);
		}

		cout << "Verbindung erfolgreich\n";
		while (1) {

			senden = STX; // < STX | Befehl | EOT >

			cout << "\n>";
			getline(cin, str);
			senden += str;

			senden += EOT;

			if (str.find("exit") != -1) {
				break;
			}

			work.write(senden);

			str = work.readLine();
			if ((str[0] != STX)) {
				cout << "STX fehlt\n";
			}
			str.erase(str.size() - 1, 1);
			if (str[str.size() - 1] != EOT) {
				cout << "EOT fehlt\n";
			}
			cout << str;
		}
	}
}

// Programm ausführen: STRG+F5 oder Menüeintrag "Debuggen" > "Starten ohne Debuggen starten"
// Programm debuggen: F5 oder "Debuggen" > Menü "Debuggen starten"

// Tipps für den Einstieg: 
//   1. Verwenden Sie das Projektmappen-Explorer-Fenster zum Hinzufügen/Verwalten von Dateien.
//   2. Verwenden Sie das Team Explorer-Fenster zum Herstellen einer Verbindung mit der Quellcodeverwaltung.
//   3. Verwenden Sie das Ausgabefenster, um die Buildausgabe und andere Nachrichten anzuzeigen.
//   4. Verwenden Sie das Fenster "Fehlerliste", um Fehler anzuzeigen.
//   5. Wechseln Sie zu "Projekt" > "Neues Element hinzufügen", um neue Codedateien zu erstellen, bzw. zu "Projekt" > "Vorhandenes Element hinzufügen", um dem Projekt vorhandene Codedateien hinzuzufügen.
//   6. Um dieses Projekt später erneut zu öffnen, wechseln Sie zu "Datei" > "Öffnen" > "Projekt", und wählen Sie die SLN-Datei aus.
