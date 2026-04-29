@echo off
setlocal enabledelayedexpansion

:: Check if git is initialized
if not exist .git (
    echo [INFO] Initializing Git repository...
    git init
)

:: Check if remote 'origin' exists
git remote get-url origin >nul 2>&1
if %errorlevel% neq 0 (
    echo [WARNING] No remote 'origin' found.
    set /p repo_url="Enter your GitHub Repository URL (e.g., https://github.com/username/repo.git): "
    if "!repo_url!"=="" (
        echo [ERROR] No URL provided. Pushing cancelled.
        pause
        exit /b
    )
    git remote add origin !repo_url!
    echo [INFO] Remote 'origin' added: !repo_url!
)

echo.
echo [1/3] Adding files to git...
git add .

echo [2/3] Committing changes...
:: Check if there are changes to commit
git diff --cached --quiet
if %errorlevel% neq 0 (
    git commit -m "Update: Intelligent City Logistics (Greedy & DP Algorithms)"
) else (
    echo [INFO] No changes to commit.
)

echo [3/3] Pushing to GitHub...
:: Try pushing to main or master
git push -u origin master
if %errorlevel% neq 0 (
    echo [INFO] Retrying with 'main' branch...
    git push -u origin main
)

if %errorlevel% equ 0 (
    echo.
    echo [SUCCESS] Successfully pushed to GitHub!
) else (
    echo.
    echo [ERROR] Failed to push. Please check your internet connection or repository permissions.
)

pause
