#pragma once
#include "tinyxml2/tinyxml2.h"
#include <string>
#include <functional>

class CTinyXml2Helper
{
public:

    //Read XML content from file
    static bool LoadXmlFile(tinyxml2::XMLDocument& doc, const wchar_t* file_path);

    //Traverse an XML node
    //fun: function object called when visiting each node
    static void IterateChildNode(tinyxml2::XMLElement* ele, std::function<void(tinyxml2::XMLElement*)> fun);

    //Get a node's attribute (never returns null; returns empty string if not found)
    static const char* ElementAttribute(tinyxml2::XMLElement* ele, const char* attr);

    //Get a node's name (never returns null; returns empty string if not found)
    static const char* ElementName(tinyxml2::XMLElement* ele);

    //Get a node's text (never returns null; returns empty string if not found)
    static const char* ElementText(tinyxml2::XMLElement* ele);

    static bool StringToBool(const char* str);
};
