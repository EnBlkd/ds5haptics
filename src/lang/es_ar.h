// SPDX-License-Identifier: MPL-2.0
// lang/es_ar.h - Español rioplatense ("argento"): only what differs from lang/es.h.
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
#pragma once

namespace ds5 {

static const LangEntry kLangEsArEntries[] = {
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nChe, el joystick está en las últimas (%d%%): la luz del micrófono queda parpadeando. Enchufalo.\n"},
    {"\nController shaken: switching to %s mode",
     "\nAgitaste el joystick: pasamos a modo %s"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s no banca el DualSense (%u s jugando sin usarlo): lo hacemos pasar por un mando %s"},
};

}  // namespace ds5
