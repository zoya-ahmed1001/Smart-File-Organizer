#include "ReportGenerator.h"

#include <iostream>
#include <iomanip>

using namespace std;

void generateReport(
    const vector<FileInfo>& files,
    const vector<vector<FileInfo>>& duplicates,
    const vector<OrganizationResult>& results
)
{
    int moved = 0;
    int skipped = 0;
    int duplicateFiles = 0;

    // Count moved and skipped files.
    for (const auto& result : results)
    {
        if (result.status == "Moved")
        {
            moved++;
        }
        else if (result.status == "Skipped")
        {
            skipped++;
        }
    }

    // Count files involved in duplicate groups.
    for (const auto& group : duplicates)
    {
        duplicateFiles += static_cast<int>(group.size());
    }

    cout << "\n";
    cout << "============================================\n";
    cout << "          FINAL ORGANIZATION REPORT\n";
    cout << "============================================\n";

    cout << "\nSUMMARY\n";
    cout << "--------------------------------------------\n";

    cout << "Total files scanned: " << files.size() << "\n";
    cout << "Successfully moved: " << moved << "\n";
    cout << "Skipped files: " << skipped << "\n";
    cout << "Duplicate groups: " << duplicates.size() << "\n";
    cout << "Files in duplicate groups: " << duplicateFiles << "\n";

    cout << "\nFILE ORGANIZATION DETAILS\n";
    cout << "--------------------------------------------\n";

    if (results.empty())
    {
        cout << "No organization results available.\n";
    }

    for (const auto& result : results)
    {
        cout << "\nFile: " << result.sourcePath << "\n";
        cout << "Destination: " << result.destinationPath << "\n";
        cout << "Status: " << result.status << "\n";
        cout << "Reason: " << result.reason << "\n";
    }

    cout << "\nDUPLICATE FILE DETAILS\n";
    cout << "--------------------------------------------\n";

    if (duplicates.empty())
    {
        cout << "No duplicate files found.\n";
    }
    else
    {
        for (size_t i = 0; i < duplicates.size(); i++)
        {
            cout << "\nDuplicate Group " << i + 1 << ":\n";

            for (const auto& file : duplicates[i])
            {
                cout << " - " << file.path << "\n";
            }
        }
    }

    cout << "\n============================================\n";
    cout << "             REPORT COMPLETED\n";
    cout << "============================================\n";
}
