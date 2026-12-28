#pragma once
#include "../app/launcher_controller.h"
#include "../components/primitives.h"
#include "../../design/icons.h"
#include "../../design/tokens.h"
#include "../../design/theme.h"
extern "C" {
#include "settings.h"
}

namespace launcher::views {

inline void install_folder(LauncherController &ctrl, const GameInstallation &game, bool busy) {
    const auto &st = ctrl.state();
    if (game.readiness == GameReadiness::NotInstalled || st.changing_game_folder)
        ImGui::TextWrapped("%s  %s", UI_TR("Install to", "Destino da instalação"), game.install_dir.c_str());
    if (game.unavailable)
        ImGui::TextWrapped("%s", UI_TR("Folder unavailable. Reconnect the drive or select another folder.",
                                      "Pasta indisponível. Reconecte o disco ou escolha outra pasta."));
    if (ui::button("##destination", game.readiness == GameReadiness::NotInstalled
                       ? UI_TR("Choose destination", "Escolher destino") : UI_TR("Change Folder", "Alterar pasta"),
                   ui::ButtonVariant::Secondary, !busy, ui_design::Icon::Folder))
        ctrl.request_choose_game_folder(game.slot);
    if (game.custom_dir) {
        const char *label = UI_TR("Default Folder", "Pasta padrão");
        ui::same_row(ui::button_width(label, false), ui_design::sc(ui_design::SP_2));
        if (ui::button("##default_dir", label, ui::ButtonVariant::Ghost, !busy))
            ctrl.reset_custom_game_folder(game.slot);
    }
    if (st.copying_install && st.copy_slot == game.slot) {
        ImGui::TextUnformatted(UI_TR("Copying and verifying", "Copiando e verificando"));
        ImGui::ProgressBar(st.copy_progress, ImVec2(-1, 0));
        if (ui::button("##cancel_copy", UI_TR("Cancel copy", "Cancelar cópia"), ui::ButtonVariant::Ghost))
            ctrl.cancel_copy();
    }
    ImGui::Spacing();
}

}  // namespace launcher::views
