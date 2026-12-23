// What this site kept in the browser before, moved or removed once. In <head>
// before boreale-site's lang.js, which reads the language chosen.
// To delete after 2027-01-31 (workbench plans/playguard/suivi.md), with its
// <script> in tools/build_site.py.
(function () {
  try {
    // The documentation's "light reading": both themes are the page's now.
    localStorage.removeItem('pg-reading');
    // The language, "pg-site-lang" (a code or folder: "fr-CA", "pt-BR",
    // "en-US"): "boreale-lang" now, the menu's data-lang (the folder,
    // "en-US" for English).
    var old = localStorage.getItem('pg-site-lang');
    if (old === null) return;
    var f = old.toLowerCase();
    f = f === 'en' || f === 'en-us' ? 'en-US' : f;
    // Only a folder lang.js knows; anything else is dropped.
    var known = ['en-US', 'fr', 'fr-ca', 'de', 'es', 'es-419', 'it', 'nl', 'pt', 'pt-br', 'ru', 'ja', 'ko',
      'zh-hans', 'zh-hant'];
    if (known.indexOf(f) >= 0 && localStorage.getItem('boreale-lang') === null) localStorage.setItem('boreale-lang', f);
    localStorage.removeItem('pg-site-lang');
  } catch (e) { /* storage refused: nothing kept */ }
})();
