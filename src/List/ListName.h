#ifndef LISTNAME_H
#define LISTNAME_H

#include <string>

class ListName
{
  public:
    // IMPORTANT: Do not instanciate this class directly. Use ListService.
    // source: what chose this list instead of the list in use (e.g. "rule · dir: ~/work"), "" otherwise
    ListName(std::string name, std::string variant, std::string source = "");
    static ListName createVariant(ListName& listName, std::string listVariant);
    std::string getName() const;
    std::string getVariant() const;
    std::string getSource() const;
    static bool isVariantExists(std::string& variant);

  private:
    std::string name;
    std::string variant;
    std::string source;
};

#endif // LISTNAME_H
