# ==========================================
#  C++ → PlantUML 클래스 다이어그램 FULL 버전
#  클래스 + 변수 + 함수 + 상속 관계
#  Safe UTF-8 / No Hangul Output Version
# ==========================================

Write-Host "Starting UML generation..."

$files = Get-ChildItem -Recurse -Include *.h, *.hpp, *.cpp
$uml = @()
$uml += "@startuml"
$uml += "set namespaceSeparator none"
$uml += "skinparam dpi 500"
$uml += "skinparam classAttributeIconSize 0"
$uml += "skinparam shadowing false"
$uml += "skinparam defaultFontName Consolas"
$uml += ""

# -------------------------
# Regex Definitions
# -------------------------
$classRegex        = '^\s*(class|struct)\s+([A-Za-z_][A-Za-z0-9_]*)'
$inheritRegex      = '^\s*class\s+([A-Za-z_][A-Za-z0-9_]*)\s*:\s*(public|protected|private)\s+([A-Za-z_][A-Za-z0-9_]*)'
$enumRegex         = '^\s*enum(\s+class)?\s+([A-Za-z_][A-Za-z0-9_]*)'
$accessRegex       = '^\s*(public|protected|private)\s*:'
$fieldRegex        = '^\s*([A-Za-z_:<>0-9\*&]+)\s+([A-Za-z_][A-Za-z0-9_]*)(\s*=\s*[^;]+)?;'
$methodRegex       = '^\s*([A-Za-z_:<>0-9\*&]+)\s+([A-Za-z_][A-Za-z0-9_]+)\s*\([^)]*\)\s*(const)?\s*;'

# -------------------------
# Class Stack Manager
# -------------------------
$currentClass = ""
$currentAccess = "public"

function Close-Class {
    param($className)
    if ($className -ne "") {
        $script:uml += "}"
    }
}

foreach ($file in $files) {
    $lines = Get-Content $file.FullName

    foreach ($line in $lines) {
        $trim = $line.Trim()

        if ($trim -eq "") { continue }

        # ===============================
        # Inheritance
        # ===============================
        if ($trim -match $inheritRegex) {
            $child = $Matches[1]
            $parent = $Matches[3]
            $uml += "$parent <|-- $child"
        }

        # ===============================
        # Enum
        # ===============================
        elseif ($trim -match $enumRegex) {
            $enumName = $Matches[2]
            Close-Class $currentClass
            $uml += "enum $enumName {"
            $uml += "}"
        }

        # ===============================
        # Class / Struct
        # ===============================
        elseif ($trim -match $classRegex) {
            Close-Class $currentClass

            $kind = $Matches[1]
            $name = $Matches[2]

            $currentClass = $name
            $currentAccess = "public"

            if ($kind -eq "struct") {
                $uml += "class $name <<struct>> {"
            }
            else {
                $uml += "class $name {"
            }
        }

        # ===============================
        # Access Modifier
        # ===============================
        elseif ($trim -match $accessRegex) {
            $currentAccess = $Matches[1]
        }

        # ===============================
        # Member Fields / Methods
        # ===============================
        elseif ($currentClass -ne "") {

            if ($trim -match $methodRegex) {
                $ret  = $Matches[1]
                $name = $Matches[2]
                $uml += "    $currentAccess $ret $name()"
            }
            elseif ($trim -match $fieldRegex) {
                $type = $Matches[1]
                $name = $Matches[2]
                if ($type -notmatch "using" -and $name -notmatch "using") {
                    $uml += "    $currentAccess $type $name"
                }
            }
        }
    }
}

Close-Class $currentClass
$uml += "@enduml"
$uml = $uml | Where-Object { $_ -notmatch 'using\s+' }
$outFile = "mega_uml_full_clean.puml"
$uml | Set-Content -Encoding UTF8 $outFile

Write-Host "UML file generated: mega_uml_full_clean.puml"

# ==========================================
# PlantUML Rendering (Infinite Resolution)
# ==========================================
$plantuml = "C:\Tools\plantuml\plantuml.jar"

Write-Host "Rendering PNG..."

java -DPLANTUML_LIMIT_SIZE=16384 -jar $plantuml $outFile -Tpng

Write-Host "Done! mega_uml_full_clean.png created."
