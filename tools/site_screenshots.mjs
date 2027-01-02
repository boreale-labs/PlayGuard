// The website's screenshots in each of the console's languages (site/README.md):
// the web simulator (web/README.md, `make web`) in a headless Chromium,
// written as <out-dir>/<language>/<screen>-dark.webp for tools/build_site.py
// to use (SITE_SCREENSHOTS=<out-dir>). The same console as the desktop smoke test's
// (tools/desktop_smoke.py): Thursday 8 October 2026, 16:00 UTC, the focus
// without its glow, a release's version badge. SITE_SCREENSHOT_THEMES:
// the themes to take (dark by default, the site's; light: <screen>.webp).
// Needs Node and Playwright (Chromium).
//   node tools/site_screenshots.mjs build-web/simulator <out-dir> [version] [language...]
// (every language when none is named; the version is the header's badge, 1.2.0).
// SITE_SCREENSHOTS_FROM=<site> downloads a published site's instead (below).
import { chromium } from 'playwright';
import { createServer } from 'node:http';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { extname, join, normalize } from 'node:path';

const [simulator, out, version = '', ...only] = process.argv.slice(2);
if (!simulator || !out) {
  console.error('usage: node tools/site_screenshots.mjs <simulator-dir> <out-dir> [version] [language...]');
  process.exit(2);
}
const LANGUAGES = ['en-US', 'fr', 'fr-CA', 'de', 'es', 'es-419', 'it', 'nl', 'pt', 'pt-BR', 'ru', 'ja', 'ko', 'zh-Hans', 'zh-Hant'];
// A key pressed until it changes nothing more: Play timer opens with the focus
// on its first line to do, further down than its top.
const TOP = 'ArrowUp to the top';
// No key: the time a toast stays on the screen. On a slow machine it can be
// gone already.
const TOAST_GONE = 'the toast gone';
// The screens the documentation shows (build_site.py's LOCALIZED_SHOTS), as the
// README's (tools/readme_screenshots.py, the same keys): each on a start of
// its own, on its tab, the focus moved into the page (the open sidebar covers
// the page's left side), then the keys to it. Never one tab after the other
// down the sidebar: a press too many there and every screen that follows is
// its neighbour (1.4.0's screens). params: the simulator's (web/params.json);
// agent: the Boréale agent on its SD card (tools/readme_screenshots.py's agent()).
const RUNS = [
  { tab: '', screens: [['dashboard', 'ArrowRight']] },
  // Its week, then Monday edited and raised by 15 minutes (the documentation's
  // "Play timer › editing a day").
  { tab: 'play_timer', screens: [['play_timer', 'ArrowRight', TOP],
    ['per_day', 'ArrowRight', 'Enter', 'ArrowUp']] },
  // Play timer's Network clock line.
  { tab: 'play_timer', screens: [['clock', 'ArrowRight', TOP, ...Array(6).fill('ArrowDown'), 'Enter']] },
  // The tab, then its first game card (under the accounts' chips), its own
  // screen: the documentation's "A game".
  { tab: 'activity', screens: [['activity', 'ArrowRight'], ['activity_game', 'ArrowDown', 'Enter']] },
  // Protection, then its first line, above PIN (to do): the age restrictions, a screen of their own.
  { tab: 'protection', screens: [['protection', 'ArrowRight'], ['restrictions', 'ArrowUp', 'Enter']] },
  { tab: 'console', screens: [['console', 'ArrowRight']] },
  { tab: 'preferences', screens: [['preferences', 'ArrowRight']] },
  // The tour's "new" scene (branding/tour.html), not in the documentation: the Weekly
  // limit set to 10 h, Eye-care pauses every 45 min (a timer that only warns,
  // the agent installed), Activity's Whole history. The first one
  // ends with a toast over it. Without one of them the tours leave the scene
  // out: not a reason to lose the hours of the others.
  { tour: true, tab: 'play_timer', screens: [['week_budget', 'ArrowRight', TOP, ...Array(2).fill('ArrowDown'), 'Enter', 'Enter',
    ...Array(4).fill('ArrowDown'), 'Enter', 'ArrowRight', 'Enter', TOAST_GONE]] },
  { tour: true, tab: 'play_timer', params: { alarm_only: '1' }, agent: true, screens: [['breaks', 'ArrowRight', TOP,
    ...Array(5).fill('ArrowDown'), 'Enter', 'Enter', 'ArrowDown', 'ArrowDown', 'Enter']] },
  { tour: true, tab: 'activity', screens: [['activity_history', ...Array(6).fill('ArrowRight'), 'ArrowLeft', 'ArrowLeft', 'Enter',
    TOP, ...Array(5).fill('ArrowDown'), 'Enter']] },
];
const THEMES = (process.env.SITE_SCREENSHOT_THEMES || 'dark').split(',').filter(Boolean);
const file = (name, theme) => `${name}${theme === 'dark' ? '-dark' : ''}.webp`;
const NOW = 1791475200;   // tools/desktop_smoke.py's PLAYGUARD_SIM_NOW

// SITE_SCREENSHOTS_FROM=<a published site's address>: its screenshots,
// downloaded rather than taken, for a pull request that changes nothing the
// screens are made of (taking them is most of the web job's time). One the
// site does not have stays missing: tools/build_site.py shows the English one.
const from = process.env.SITE_SCREENSHOTS_FROM;
if (from) {
  let count = 0;
  for (const lang of only.length ? only : LANGUAGES) {
    for (const [name] of RUNS.flatMap((r) => r.screens)) {
      for (const theme of THEMES) {
        const res = await fetch(new URL(`assets/images/screenshots/${lang}/${file(name, theme)}`, from)).catch(() => null);
        if (!res?.ok || !res.headers.get('content-type')?.startsWith('image/')) continue;
        await mkdir(join(out, lang), { recursive: true });
        await writeFile(join(out, lang, file(name, theme)), Buffer.from(await res.arrayBuffer()));
        count++;
      }
    }
  }
  console.log(`${count} screenshots from ${from} in ${out}`);
  process.exit(0);
}

// The simulator needs threads, so a cross-origin isolated page (web/serve.py's headers).
const TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.css': 'text/css', '.json': 'application/json',
  '.wasm': 'application/wasm', '.data': 'application/octet-stream', '.png': 'image/png', '.svg': 'image/svg+xml' };
const server = createServer(async (req, res) => {
  // normalize() of an absolute path never climbs above it: the files stay the simulator's.
  let path = normalize(decodeURIComponent(new URL(req.url, 'http://x').pathname));
  if (path.endsWith('/')) path += 'index.html';
  try {
    const body = await readFile(join(simulator, path));
    res.writeHead(200, { 'Content-Type': TYPES[extname(path)] ?? 'application/octet-stream',
      'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' });
    res.end(body);
  } catch {
    res.writeHead(404).end();
  }
});
await new Promise((r) => server.listen(0, '127.0.0.1', r));
const base = `http://127.0.0.1:${server.address().port}/`;
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

// The screen above the footer, small and grey: enough to tell whether a
// press did anything. SwiftShader draws the focus' shadow a little
// differently from one frame to the next: a few pixels apart is the same.
const screen = (page) => page.evaluate(() => {
  const c = document.createElement('canvas');
  c.width = 160;
  c.height = 80;
  const g = c.getContext('2d');
  g.drawImage(document.getElementById('canvas'), 0, 0, 1280, 640, 0, 0, 160, 80);
  const rgba = g.getImageData(0, 0, 160, 80).data;
  return Array.from({ length: 160 * 80 }, (_, i) => (rgba[4 * i] + rgba[4 * i + 1] + rgba[4 * i + 2]) / 3);
});
const differ = (a, b) => a.filter((v, i) => Math.abs(v - b[i]) > 16).length > 8;

// `ms` and `frames` more frames of the page: on a machine that draws one a
// second, a wait in milliseconds alone sees the same frame twice.
const wait = (page, ms, frames) => page.evaluate(([ms, frames]) => new Promise((done) => {
  const start = performance.now();
  const next = () => (frames-- <= 0 && performance.now() - start >= ms ? done() : requestAnimationFrame(next));
  requestAnimationFrame(next);
}), [ms, frames]);

// The screen once it stopped moving: the same twice, 0.4 s and a few frames
// apart (25 times at most).
async function still(page) {
  let last = await screen(page);
  for (let i = 0; i < 25; i++) {
    await wait(page, 400, 3);
    const now = await screen(page);
    if (!differ(now, last)) return now;
    last = now;
  }
  return last;
}

// The console's button of a key (Aurore's ControllerButton, the kit's web/simulator.js),
// down and up between two frames: exactly one press for PlayGuard. A key held
// by Playwright lasts as long as a slow frame, which repeats it past 0.25 s.
const BUTTONS = { ArrowUp: 3, ArrowRight: 4, ArrowDown: 5, ArrowLeft: 6, Enter: 13 };
const press = (page, key) => page.evaluate((button) => {
  window.Module._aurore_web_button(button, 1);
  window.Module._aurore_web_button(button, 0);
}, BUTTONS[key]);

// One start of PlayGuard in `lang` and its screens. A browser of its own:
// SwiftShader's WebGL can crash one (its GPU process), which then opens no
// page; it takes nothing else along.
async function run(lang, theme, { tab, params = {}, agent, screens }) {
  const browser = await chromium.launch({
    executablePath: process.env.CHROMIUM_PATH || undefined,
    // WebGL 2 without a GPU; and no proxy for a page served from this machine.
    args: ['--no-proxy-server', '--ignore-gpu-blocklist', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'],
  });
  try {
    const context = await browser.newContext({ viewport: { width: 1600, height: 1000 }, timezoneId: 'UTC', colorScheme: theme });
    const page = await context.newPage();
    // The footer's clock follows the browser's: from the smoke test's 16:00 too.
    await page.clock.install({ time: new Date(NOW * 1000) });
    await page.clock.resume();
    // The documentation shows Boréale's look: its sidebar is what the keys below follow.
    const query = new URLSearchParams({ look: 'boreale', lang, theme, still_focus: '1', now: String(NOW), ...params });
    if (tab) query.set('tab', tab);
    if (version) query.set('version', `${version}:`);
    await page.goto(`${base}?${query}`);
    await page.waitForFunction(() => document.getElementById('overlay')?.hidden, null, { timeout: 120000 });
    // The first screen, as the page says it (simulator.js: "start-up:
    // first screen ready" in PlayGuard's log), as the kit's web_smoke.py waits
    // for it: Cadran's dark theme is the loading screen's navy, so no pixel
    // tells them apart. Then a moment for its icons.
    await page.waitForFunction(() => ['ready', 'error'].includes(document.body?.dataset.playguard),
      null, { timeout: 120000, polling: 250 });
    if (await page.evaluate(() => document.body.dataset.playguard) === 'error') {
      throw new Error(`${lang}/${theme}: PlayGuard did not start`);
    }
    await sleep(1000);
    if (agent) {
      await page.evaluate(() => {
        const { FS } = window.Module;
        const contents = '/playguard_data/sd/atmosphere/contents/4200000000504741';
        FS.mkdirTree(`${contents}/flags`);
        FS.writeFile(`${contents}/exefs.nsp`, `PFS0${'made-up agent'.repeat(64)}`);
        FS.writeFile(`${contents}/version.txt`, 'version=9.9.9\n');
      });
    }
    await page.focus('#canvas');
    for (const [name, ...keys] of screens) {
      // PlayGuard drops a press while a screen opens: each one waits for a
      // still screen (an editor that opens a picker, Aurore's animations),
      // then must change it (above the footer, whose clock always does), else
      // it is pressed again, after 8 s (pressed again too soon, the focus
      // would go one further).
      for (const key of keys) {
        if (key === TOP) {
          for (let last = await still(page), same = 0; same < 2;) {
            await press(page, 'ArrowUp');
            await wait(page, 400, 3);
            const now = await still(page);
            same = differ(now, last) ? 0 : same + 1;
            last = now;
          }
          continue;
        }
        if (key === TOAST_GONE) {
          await wait(page, 8000, 10);
          continue;
        }
        const before = await still(page);
        let changed = false;
        for (let attempt = 0; attempt < 3 && !changed; attempt++) {
          await press(page, key);
          for (let i = 0; i < 32 && !changed; i++) {
            await wait(page, 250, 2);
            changed = differ(await screen(page), before);
          }
        }
        if (!changed) throw new Error(`${lang}/${name}: ${key} changed nothing`);
      }
      await still(page);
      const url = await page.evaluate(() => document.getElementById('canvas').toDataURL('image/webp', 0.9));
      if (!url.startsWith('data:image/webp')) throw new Error(`${lang}/${name}: no WebP from the canvas`);
      await mkdir(join(out, lang), { recursive: true });
      await writeFile(join(out, lang, file(name, theme)), Buffer.from(url.split(',')[1], 'base64'));
    }
  } finally {
    await browser.close().catch(() => {});
  }
}

// Three tries: a start that never finished, or a browser that crashed, is taken again.
async function runAgain(lang, theme, screens) {
  for (let attempt = 1; ; attempt++) {
    try {
      await run(lang, theme, screens);
      return screens.screens.length;
    } catch (e) {
      if (attempt === 3 && !screens.tour) throw e;
      if (attempt === 3) {
        console.warn(`::warning::${lang}: no ${screens.screens[0][0]} for the tour: ${String(e.message).split('\n')[0]}`);
        return 0;
      }
      console.warn(`${lang}/${theme}/${screens.screens[0][0]}: ${String(e.message).split('\n')[0]} (try ${attempt + 1})`);
    }
  }
}

// A few languages at once (SITE_SCREENSHOT_JOBS, 3 by default): each page
// runs PlayGuard on the CPU (no GPU, WebGL through SwiftShader).
const queue = [...(only.length ? only : LANGUAGES)];
const jobs = Math.max(1, Number(process.env.SITE_SCREENSHOT_JOBS) || 3);
let count = 0;
try {
  await Promise.all(Array.from({ length: jobs }, async () => {
    for (let lang; (lang = queue.shift());) {
      for (const theme of THEMES) {
        for (const screens of RUNS) {
          // Awaited first: `count +=` would read count before the others add theirs.
          const taken = await runAgain(lang, theme, screens);
          count += taken;
        }
      }
      console.log(`${lang}: done`);
    }
  }));
} finally {
  server.close();
}
console.log(`${count} screenshots in ${out}`);
