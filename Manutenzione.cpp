#include<iostream>
#include<cstdlib>
#include<string>
#include<ctime>
using namespace std;

#include <ctime>

void Report(const string& text){
    string userProfile = getenv("USERPROFILE");
    string path = userProfile + "\\Desktop\\Report_Manutenzione.txt";

    FILE* file = fopen(path.c_str(), "a");
    if(!file){
        cout << "Impossibile creare il report!" << endl;
        return;
    }

    // Timestamp
    time_t now = time(0);
    tm* localTime = localtime(&now);

    char timeBuffer[64];
    strftime(timeBuffer, sizeof(timeBuffer), "%d/%m/%Y %H:%M:%S", localTime);

    fprintf(file, "\n==============================\n");
    fprintf(file, "Data e ora: %s\n", timeBuffer);
    fprintf(file, "%s\n", text.c_str());
    fprintf(file, "==============================\n");

    fclose(file);
}



bool checkDiskError(){
    FILE* pipe = _popen("chkdsk C:", "r");
    if(!pipe)return false;
    char buffer[256];
    string output = "";
    while(fgets(buffer, sizeof(buffer), pipe) !=NULL){
        output+= buffer;
    }
    
    _pclose(pipe);
    if(output.find("errori") != string::npos ||
        output.find("corrupted") != string::npos ||
        output.find("bad sectors") != string::npos ||
        output.find("Sono stati rilevati problemi") != string::npos ||
        output.find("Mappa di bit del volume non corretta") != string::npos){
        return true;
    }

    return false;
}



void runCheck(){
    cout<<"Eseguo controllo sul disco"<<endl;
    system("chkdsk C:");
    if(checkDiskError()){
    	cout<<"Errori rilevati! Avvio modalita' correttiva"<<endl;
    	system("chkdsk C: /scan");
	}else{
		cout<<"Nessun errore rilevato sul disco!"<<endl;
	}
    cout<<"Eseguo controllo del FileSystem"<<endl;
    system("sfc /scannow");
    cout<<"Eseguo il controllo del Volume di Windows"<<endl;
    system("dism /online /cleanup-image /restorehealth");
    Report("Pulizia dei file temporanei completata.");
}

void runClean(){
    cout<<"Pulizia dei file temporanei dal sistema"<<endl;
    system("del /q /f %temp%\\*");
    system("del /q /f C:\\Windows\\Temp\\*");
    system("del /q /f C:\\Windows\\Prefetch\\*");
    Report("Pulizia dei file temporanei completata.");
}

int main(){

    int scelta;
    
    while(true){

    cout<<"\n===Benventuto nel programma di prima manutenzione Windows=================="<<endl;
    cout<<"###########################################################################"<<endl;
    cout<<"\n===1) Correzione degli errori di Windws e controllo integrita' del DISCO==="<<endl;
    cout<<"\n===2) Pulizia dei file inutili di sistema e profilo utente================="<<endl;
    cout<<"\n===3) Exit ================================================================"<<endl;
    cout<<"\n===Scegli l'operazione da eseguire: ======================================="<<endl;
    cin>> scelta;
	
    switch(scelta){
        case 1:
            runCheck();
            break;
        case 2:
            runClean();
            break;
        case 3:
            cout<<"===Uscita dal programma!==="<<endl;
            return 0;
        default:
            cout<<"SCELTA NON VALIDA!"<<endl;
            continue;
     }
    }
    return 0;

}