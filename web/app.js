// What is PlayGuard's own in its web simulator (web/app.js): boreale-kit's
// web/simulator.js, sim_logic.js and sw.js read it. Loaded by the page and by
// the service worker: nothing runs here but the definitions.
'use strict';

(function (root) {
  // What the time buttons add to `skip`, in minutes.
  const SKIPS = [5, 15, 60];
  // The tour (tour=1): the places of the home, or the tabs where the look has
  // them, then an hour of play.
  const TOUR_PLACES = 'w10.say:overview.w45.r.say:week.w45.r.say:rules.w50.l*2.say:time.w15.s:skip=3600.w45.say:end.w60';
  const TOUR = 'w10.say:overview.w45.down.say:activity.w45.down.say:play_timer.w45.down*2.say:console.w45' +
               '.up*4.say:time.w15.s:skip=3600.w45.say:end.w60';

  // ---- What the line under the screen says (tested on its own) -----------

  // `+1 h 5 min` for a time moved on by that many seconds; '' for none.
  function skipText(seconds) {
    const s = Math.max(0, Number(seconds) || 0);
    const h = Math.floor(s / 3600), min = Math.floor((s % 3600) / 60);
    return s ? `+${h ? `${h} h ` : ''}${min || !h ? `${min} min` : ''}`.trim() : '';
  }

  // A time spent or left: "1 h 20 min", "2 h", "45 min", "30 s".
  function durationText(seconds) {
    const s = Math.max(0, Math.floor(Number(seconds) || 0));
    if (s < 60) return `${s} s`;
    const h = Math.floor(s / 3600), min = Math.floor((s % 3600) / 60);
    return `${h ? `${h} h ` : ''}${min || !h ? `${min} min` : ''}`.trim();
  }

  // The line's parts, each a page text and what fills it ({game}, {t}), and
  // its tone: `free` unlocked, `stop` the game suspended, `warn` past the
  // limit while the console only warns, `ok` otherwise.
  function consoleLine(c) {
    const parts = [c.game ? ['console_game', { game: c.game }] : ['console_no_game', {}],
                   ['console_spent', { t: durationText(c.spent) }]];
    let tone = 'ok';
    if (c.unlocked) { parts.push(['console_unlocked', {}]); tone = 'free'; }
    else if (c.restricted) { parts.push(['console_suspended', {}]); tone = 'stop'; }
    else if (c.alarm_only && c.left < 0) { parts.push(['console_warning', { t: durationText(-c.left) }]); tone = 'warn'; }
    else if (c.limit >= 0 && c.left > 0) parts.push(['console_left', { t: durationText(c.left) }]);
    else if (c.limit < 0) parts.push(['console_no_limit', {}]);
    return { parts, tone };
  }

  // ---- The time -----------------------------------------------------------

  const skipNow = (sim) => Math.max(0, Number(sim.current.get('skip')) || 0);

  function showSkip(sim) {
    sim.$('skip-shown').textContent = skipText(skipNow(sim));
    sim.$('skip-reset').disabled = !skipNow(sim);
  }

  // The console's time moved on by `seconds` (0: back to now), a game played
  // all along: live, so PlayGuard keeps running.
  function moveTime(sim, seconds) {
    const values = new Map(sim.current);
    const s = seconds ? skipNow(sim) + seconds : 0;
    if (s) values.set('skip', String(s)); else values.delete('skip');
    sim.apply(values);
    showSkip(sim);
    sim.canvas.focus();
  }

  function setUpTime(sim) {
    const box = sim.$('time-buttons');
    for (const min of SKIPS) {
      const label = min % 60 ? sim.t('plus_min').replace('{n}', min) : sim.t('plus_hour').replace('{n}', min / 60);
      const button = sim.el('button', { type: 'button', class: 'btn', text: label });
      button.dataset.audience = `sim:time ${min}`;
      button.addEventListener('click', () => moveTime(sim, min * 60));
      box.append(button);
    }
    sim.$('skip-reset').addEventListener('click', () => moveTime(sim, 0));
    showSkip(sim);
  }

  // ---- The console ---------------------------------------------------------
  //
  // The line under the screen, once a second from the first screen on: what
  // the simulated console does (playguard_web_console(),
  // source/sim/web_page.cpp). With keep=1 it lives on: its time played counts
  // in real time and stays from one visit to the next, and Restart the console
  // ends a temporary unlock.

  const fill = (s, vars) => s.replace(/\{(\w+)\}/g, (m, k) => vars[k] ?? m);
  let consoleWas = null;          // the last reading, for what changed since

  function readConsole(sim) {
    if (!sim.running) return;
    const { $, t, log, toast } = sim;
    let c;
    try {
      c = JSON.parse(root.Module.ccall('playguard_web_console', 'string', [], []));
    } catch (e) {
      log(`console: ${e}`, true);
      return;
    }
    const { parts, tone } = consoleLine(c);
    $('console-text').textContent = parts.map(([key, vars]) => fill(t(key), vars)).join(' · ');
    $('console-text').title = t(c.living ? 'console_living' : 'console_frozen');
    $('console-living').textContent = t('console_living');
    $('console-living').hidden = !c.living;
    $('console-restart').hidden = !c.living;
    const line = $('console-line');
    line.dataset.tone = tone;
    line.hidden = false;
    const was = consoleWas;
    consoleWas = c;
    if (!was) return;
    const game = c.game || was.game;
    if (c.restricted && !was.restricted) {
      toast(fill(t(game ? 'console_suspended_toast' : 'console_restricted_toast'), { game }));
      log(`console: time's up, ${game || 'play'} suspended`);
    } else if (c.alarm_only && c.left < 0 && was.left >= 0 && !c.unlocked) {
      toast(t('console_warning_toast'));
      log("console: time's up, a warning only");
    }
  }

  // The data folder to IndexedDB first, then the page again: PlayGuard starts
  // on the console as the restart left it.
  function restartConsole(sim) {
    if (!sim.running || !root.Module?.FS) return;
    root.Module.ccall('playguard_web_console_restart', null, [], []);
    sim.log('console: restarted');
    sim.freeze();   // no other write of the folder meanwhile
    sim.writeData(() => location.reload());
  }

  function setUpConsole(sim) {
    sim.$('console-restart').addEventListener('click', () => restartConsole(sim));
    readConsole(sim);
    setInterval(() => readConsole(sim), 1000);
  }

  const SimApp = {
    name: 'PlayGuard',
    id: 'playguard',               // playguard.js, its ccalls, PLAYGUARD_SIM_*, <body data-playguard>
    storage: 'pg',                 // what the page keeps in localStorage (web/theme.js reads it too)
    repo: 'boreale-labs/PlayGuard',
    siteSource: 'guard',           // utm_source of the links to Boréale's sites
    data: '/playguard_data',       // util/paths.cpp's data folder
    keptPerDeployment: false,
    configSchema: null,
    config: { screens_seen: 99 },  // the simulator is never an update: no "settings have moved" card
    lookAskWith: 'not_set_up',
    buildFiles: [],
    reports: true,
    reportQuery: (body, build) => ({ template: '1-bug.yml', title: '[simulator] ', steps: body, version: `simulator, ${build}`, launcher: 'web simulator' }),
    tourSteps: (sim) => ((sim.current.get('look') ?? sim.known.get('look')?.default) === 'horizon' ? TOUR_PLACES : TOUR),
    logic: { skipText, durationText, consoleLine },
    page: { setUp: setUpTime, applied: showSkip, ready: setUpConsole },
  };
  if (typeof module === 'object' && module.exports) module.exports = SimApp;
  else root.SimApp = SimApp;
})(typeof self !== 'undefined' ? self : this);
