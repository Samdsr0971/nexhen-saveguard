/* SaveGuard game picker: lists games that have saves (title ID + the
   game's own icon from app metadata), toggle to select, then back up
   only the selected games. Copy only; originals are never touched. */

#include "globals.h"
#include "ipc.h"
#include "system.h"
#include "system_includes.h"
#include "xml.h"

#include "defs.h"
#include "funcs.h"
#include "helpers.h"
#include "toolbox_internal.h"

#include <set>

namespace {
std::set<std::string> selected_games;
constexpr const char *kGamePrefix = "id_saveguard_game_";

std::string game_icon(const std::string &title_id) {
#ifdef __PROSPERO__
  return doubled_slashes("/user/appmeta/" + title_id + "/icon0.png");
#else
  return "file:///user/appmeta/" + title_id + "/icon0.png";
#endif
}
} // namespace

void append_saveguard(XMLDocument &doc, XMLElement *list) {
  add_row(doc, list, "button", "id_saveguard_backup_selected",
          "Back Up Selected Games",
          "Copies only the games switched on below", "download");
  add_row(doc, list, "button", "id_saveguard_backup_all",
          "Back Up All Games", "Copies every game save (copy only)",
          "download");

  std::map<std::string, std::string> names;

  for (const InstalledTitle &title : read_title_list())
    names[title.id] = title.name;

  size_t count = 0;

  for (const std::string &title_id :
       split_lines(daemon_list(LIST_SAVEGUARD))) {
    if (title_id.size() != 9 || count >= kMaxRows)
      continue;

    std::string name = names.count(title_id) && !names[title_id].empty()
                           ? names[title_id]
                           : title_id;
    XMLElement *row =
        add_row(doc, list, "toggle_switch", kGamePrefix + title_id, name,
                title_id, nullptr);

    row->SetAttribute("icon", game_icon(title_id).c_str());
    row->SetAttribute("value", selected_games.count(title_id) ? "1" : "0");
    count++;
  }

  if (!count)
    add_label(doc, list, "id_saveguard_none",
              "No game saves found yet; Back Up All still writes a log");
}

bool saveguard_row_press(const std::string &id, const std::string &value) {
  if (id.rfind(kGamePrefix, 0) == 0) {
    std::string title_id = id.substr(strlen(kGamePrefix));

    for (char &c : title_id)
      c = toupper((unsigned char)c);

    if (value == "1")
      selected_games.insert(title_id);
    else
      selected_games.erase(title_id);

    return true;
  }

  if (id == "id_saveguard_backup_all") {
    if (!ipc_send(ACTION, {(int32_t)ACTION_SAVEGUARD_BACKUP, ""}))
      notify("SaveGuard could not start");

    return true;
  }

  if (id == "id_saveguard_backup_selected") {
    if (selected_games.empty()) {
      notify("SaveGuard: switch on at least one game first");
      return true;
    }

    std::string csv;

    for (const std::string &title_id : selected_games)
      csv += (csv.empty() ? "" : ",") + title_id;

    if (!ipc_send(ACTION, {(int32_t)ACTION_SAVEGUARD_BACKUP, csv}))
      notify("SaveGuard could not start");

    return true;
  }

  return false;
}
