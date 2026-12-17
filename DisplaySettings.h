#pragma once
#include "CellStyle.h"
#include <fstream>
#include <map>

enum class DisplayMode { Standard, Enemies,Impassable,StatusCells};

constexpr int displayModeCount = 4;

template <bool useFile>
class DisplaySettings{
    private:
        std::map<std::string, CellStyle> styles[displayModeCount];
        bool loaded = true;

        void SetDefault(){
            for (auto& style : styles){
                style["player"] = {"ROBO", ""};
                style["enemy"] = {"enemy", ""};
                style["ally"] = {"ally", ""};
                style["factory"] = {"FCTR", ""};
                style["wall"] = {"x", ""};
                style["unknown"] = {"?", ""};
                style["empty"] = {"", ""};
                style["status"] = {"", ""};
            }
        }

        bool LoadFromFile(){
            std::ifstream file("visual.txt");
            if (not file) return false;
            std::string name, symbol;
            int mode, color;
            bool hasSettings = false;

            while (file >> name){
                if (not (file >> mode >> symbol >> color)) return false;
                if (mode < 0 or mode >= displayModeCount) return false;
                if (styles[mode].count(name) == 0) return false;
                if (symbol.size() > 6) return false;

                if (not ((color >= 30 and color <= 37) or (color >= 90 and color <= 97)))
                    return false;

                styles[mode][name] = {symbol, "\033[" + std::to_string(color) + "m"};
                hasSettings = true;
            }
            return hasSettings and file.eof() and not file.bad();
        }

    public:
        DisplaySettings(){
            SetDefault();
            if (useFile and not LoadFromFile()){
                SetDefault();
                loaded = false;
            }
        }
        bool IsLoaded() const{
            return loaded;
        }
        const CellStyle& GetStyle(DisplayMode mode, const std::string& name) const{
            int index = static_cast<int>(mode);
            return styles[index].at(name);
        }
};