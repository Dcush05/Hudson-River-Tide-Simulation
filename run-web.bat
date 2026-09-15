@echo off
setlocal enabledelayedexpansion


echo Running test website 
start python -m http.server 8080
start http://localhost:8080

