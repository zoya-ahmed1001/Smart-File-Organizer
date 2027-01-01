
#include "PreviewManager.h"

#include <iostream>
#include <iomanip>

using namespace std;

void displayPreview(
    const vector<FileInfo>& files,
    const vector<string>& destinationPaths)
{
    cout << "\n";
    cout << "==============================================\n";
    cout << "          SMART FILE ORGANIZER\n";
    cout << "             ORGANIZATION PREVIEW\n";
    cout << "==============================================\n";

    // Handle an empty file list.
    if (files.empty())
    {
        cout << "\nNo files available for preview.\n";
        cout << "==============================================\n";
        return;
    }

    // Display the total number of files.
    cout << "\nTotal files to organize: "
         << files.size() << "\n";

    cout << "\n----------------------------------------------\n";

    // Display source and destination for every file.
    for (size_t i = 0; i < files.size(); i++)
    {
        cout << "\nFile Number: " << i + 1 << "\n";

        cout << "----------------------------------------------\n";

        cout << "File Name: "
             << files[i].name << "\n";

        cout << "Category: "
             << files[i].category << "\n";

        cout << "Extension: "
             << (files[i].extension.empty()
                     ? "No extension"
                     : files[i].extension)
             << "\n";

        cout << "\nSource Path:\n";

        cout << files[i].path << "\n";

        cout << "\nPlanned Destination:\n";

        if (i < destinationPaths.size()
            && !destinationPaths[i].empty())
        {
            cout << destinationPaths[i] << "\n";
        }
        else
        {
            cout << "Destination unavailable.\n";
        }

        cout << "----------------------------------------------\n";
    }

    cout << "\n==============================================\n";
    cout << "          PREVIEW COMPLETED\n";
    cout << "==============================================\n";

    cout << "\nNo files have been moved or modified.\n";
}
