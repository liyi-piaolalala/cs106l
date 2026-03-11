#include "spellcheck.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  /* TODO: Implement this method */
  auto tmp=find_all(source.begin(),source.end(),[](int s){return std:: isspace(s);});
  std::set<Token> tokens;
  std::transform(tmp.begin(),tmp.end()-1,tmp.begin()+1,std::inserter(tokens,tokens.end()),[&source](auto begin,auto end){return Token(source,begin,end);});/* set迭代器为常量迭代器，不可以复制不满足transform要求，故而要使用插入迭代器*/
  std::erase_if(tokens,[](const auto& token){return token.content.empty();});
  return std::move(tokens);
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  /* TODO: Implement this method */
  namespace rv=std::ranges::views;
  auto tmp=source |rv::filter([&](auto& token){return !(dictionary.contains(token.content));})
                  |rv::transform([&dictionary](auto& token){
                    auto tmp1=dictionary |rv::filter([&](const auto& word){
                      return levenshtein(word,token.content)<2;
                    });
                    std::set<std::string> suggestions(tmp1.begin(),tmp1.end());
                    return Misspelling{token,suggestions};})
                  |rv::filter([](const auto& mispell){return !(mispell.suggestions.empty());});
  return std::set<Misspelling>(tmp.begin(),tmp.end());
};

/* Helper methods */

#include "utils.cpp"