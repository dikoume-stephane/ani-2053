#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int format = 0, exportateur = 0, chargeur = 0, inexplique = 0;
    int aVerifier = 0, questionsTotal = 0, chargeurHorsDeCause = 0;

    for (int i = 0; i < n; ++i)
    {
        string prop, r1, r2, r3;
        cin >> prop >> r1 >> r2 >> r3;

        string cause, action;
        int q = 0;

        // R1 : le format prévoit-il cette propriété ?
        ++q;
        if (r1 == "NON")
        {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
        }
        else if (r1 == "?")
        {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
        }
        else
        {
            // R2 : est-elle écrite dans les octets du fichier ?
            ++q;
            if (r2 == "NON")
            {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
            }
            else if (r2 == "?")
            {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
            }
            else
            {
                // R3 : le chargeur la lit-il ?
                ++q;
                if (r3 == "NON")
                {
                    cause = "CHARGEUR";
                    action = "CORRIGER_LE_CHARGEUR";
                }
                else if (r3 == "?")
                {
                    cause = "A_VERIFIER";
                    action = "LIRE_LE_CHARGEUR";
                }
                else
                {
                    cause = "INEXPLIQUE";
                    action = "CHERCHER_AILLEURS";
                }
            }
        }

        if (cause == "FORMAT")
            ++format;
        else if (cause == "EXPORTATEUR")
            ++exportateur;
        else if (cause == "CHARGEUR")
            ++chargeur;
        else if (cause == "INEXPLIQUE")
            ++inexplique;
        else
            ++aVerifier;

        if (cause == "FORMAT" || cause == "EXPORTATEUR")
            ++chargeurHorsDeCause;
        questionsTotal += q;

        cout << prop << " " << cause << " " << action << " " << q << "\n";
    }

    cout << "FORMAT " << format << "\n";
    cout << "EXPORTATEUR " << exportateur << "\n";
    cout << "CHARGEUR " << chargeur << "\n";
    cout << "INEXPLIQUE " << inexplique << "\n";
    cout << "A_VERIFIER " << aVerifier << "\n";
    cout << "QUESTIONS " << questionsTotal << "\n";
    cout << "CHARGEUR_HORS_DE_CAUSE " << chargeurHorsDeCause << "\n";
    return 0;
}
