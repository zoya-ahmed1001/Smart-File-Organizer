
#include "FileOrganizer.h"

#include <filesystem>
#include <system_error>
#include <exception>

namespace fs = std::filesystem;

std::vector<OrganizationResult> organizeFiles(
    const std::vector<FileInfo>& files,
    const std::vector<std::string>& destinationPaths,
    bool confirmed
)
{
    std::vector<OrganizationResult> results;

    if (files.size() != destinationPaths.size())
    {
        return results;
    }

    for (std::size_t i = 0; i < files.size(); ++i)
    {
        OrganizationResult result;

        result.sourcePath = files[i].path;
        result.destinationPath = destinationPaths[i];

        if (!confirmed)
        {
            result.status = "Skipped";
            result.reason = "Operation cancelled by user";
            results.push_back(result);
            continue;
        }

        try
        {
            fs::path source(files[i].path);
            fs::path destination(destinationPaths[i]);

            if (destinationPaths[i].empty())
            {
                result.status = "Skipped";
                result.reason = "Destination path unavailable";
            }
            else if (!fs::exists(source) ||
                     !fs::is_regular_file(source))
            {
                result.status = "Skipped";
                result.reason = "Source file does not exist";
            }
            else if (fs::exists(destination))
            {
                result.status = "Skipped";
                result.reason = "Destination file already exists";
            }
            else
            {
                std::error_code error;

                // Create destination folders only after confirmation.
                fs::create_directories(destination.parent_path(), error);

                if (error)
                {
                    result.status = "Skipped";
                    result.reason = "Cannot create destination folder: "
                                    + error.message();
                }
                else
                {
                    bool copied = fs::copy_file(
                        source,
                        destination,
                        fs::copy_options::none,
                        error
                    );

                    if (!copied || error)
                    {
                        result.status = "Skipped";
                        result.reason = error
                            ? error.message()
                            : "File copy failed";
                    }
                    else
                    {
                        error.clear();
                        fs::remove(source, error);

                        if (error)
                        {
                            // Avoid leaving an extra copy if removal fails.
                            std::error_code cleanupError;
                            fs::remove(destination, cleanupError);

                            result.status = "Skipped";
                            result.reason =
                                "Source removal failed: " + error.message();
                        }
                        else
                        {
                            result.status = "Moved";
                            result.reason = "File moved successfully";
                        }
                    }
                }
            }
        }
        catch (const fs::filesystem_error& error)
        {
            result.status = "Skipped";
            result.reason = error.what();
        }
        catch (const std::exception& error)
        {
            result.status = "Skipped";
            result.reason = error.what();
        }

        results.push_back(result);
    }

    return results;
}
