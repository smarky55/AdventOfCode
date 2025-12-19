#include "Day7.h"

static Day7 s_day;

Day7::DataT Day7::parseInput(const std::string& input) {
  std::vector<std::string> splitInput;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    splitInput.push_back(line);
  }

  Dir rootFolder("");
  parseFolder(++splitInput.begin(), splitInput.end(), rootFolder);

  return rootFolder;
}

static size_t folderSize(const Day7::Dir& directory) {
  size_t size = 0;
  for (auto& obj : directory.children) {
    if (auto dir = dynamic_cast<Day7::Dir*>(obj.get())) {
      size += folderSize(*dir);
    } else if (auto file = dynamic_cast<Day7::File*>(obj.get())) {
      size += file->size;
    }
  }
  return size;
}

static size_t getPart1(const Day7::Dir& directory){
  size_t size = 0;
  for (auto& obj : directory.children) {
    if (auto dir = dynamic_cast<Day7::Dir*>(obj.get())) {
      size_t dirSize = folderSize(*dir);
      if (dirSize < 100000) {
        size += dirSize;
      }
      size += getPart1(*dir);
    }
  }
  return size;
}

int Day7::runPart1(const DataT& data) {
  return getPart1(data);
}

static std::set<size_t> getPart2(const Day7::Dir& directory, size_t requiredToDelete) {
  std::set<size_t> candidates;
  for(auto& obj : directory.children) {
    if (auto dir = dynamic_cast<Day7::Dir*>(obj.get())) {
      size_t dirSize = folderSize(*dir);
      if (dirSize > requiredToDelete) {
        candidates.insert(dirSize);
      }
      candidates.merge(getPart2(*dir, requiredToDelete));
    }
  }
  return candidates;
}

int Day7::runPart2(const DataT& data) {
  std::set<size_t> candidates = getPart2(data, 30'000'000- (70'000'000 - folderSize(data)));
  return std::ranges::min(candidates);
}

void Day7::parseFolder(
    std::vector<std::string>::const_iterator& instruction,
    std::vector<std::string>::const_iterator end,
    Dir& object) {
  std::regex cdCommand{"\\$ cd ([\\w.]+)"};
  std::regex lsCommand{"\\$ ls"};
  std::regex lsResponse{"(dir|\\d+) ([\\w.]+)"};

  std::smatch match;
  while (instruction != end) {
    if (std::regex_match(*instruction, match, cdCommand)) {
      instruction++;
      std::string newFolderName = match[1];
      if (newFolderName == "..") {
        return;
      }

      auto newFolderIt = std::ranges::find_if(
          object.children, [newFolderName](auto& child) { return child->name == newFolderName; });
      parseFolder(instruction, end, dynamic_cast<Dir&>(*newFolderIt->get()));
    } else if (std::regex_match(*instruction, match, lsCommand)) {
      instruction++;
      while (instruction != end && std::regex_match(*instruction, match, lsResponse)) {
        if (match[1] == "dir") {
          object.children.push_back(std::make_unique<Dir>(match[2]));
        } else {
          object.children.push_back(std::make_unique<File>(match[2], std::stoi(match[1])));
        }
        instruction++;
      }
    }
  }
}
