// The compatibility page's console reports (site/README.md, "Console reports"): read from the branch
// `console-reports` when the page is looked at, counted by console and firmware. It counts and never
// concludes: what PlayGuard supports is what the page says above. What is counted comes first and has
// nothing of the page, so that the tests run it (tools/test_console_reports.py).
(() => {
  'use strict';
  const RESULTS = ['works', 'partly', 'fails'];
  const NAMES = { switch: 'Nintendo Switch', switch2: 'Nintendo Switch 2' };
  const order = (firmware) => String(firmware).split('.').reduce((n, part) => n * 100 + Number(part || 0), 0);

  // {groups: [{console, firmware, reports}], latest: [reports], total}; null for a file this page cannot
  // read (another schema) or with nowhere to answer. Unknown keys and unknown consoles are passed over.
  const count = (file) => {
    if (!file || file.schema !== 1 || !file.open || !Array.isArray(file.reports)) return null;
    const known = file.reports.filter((one) => one && NAMES[one.console] && RESULTS.includes(one.result) && one.firmware)
      .sort((a, b) => String(b.at).localeCompare(String(a.at)));
    const groups = new Map();
    for (const one of known) {
      const key = `${one.console} ${order(one.firmware)}`;
      if (!groups.has(key)) groups.set(key, { console: one.console, firmware: one.firmware, reports: [] });
      groups.get(key).reports.push(one);
    }
    const sorted = [...groups.values()].sort((a, b) => a.console.localeCompare(b.console) || order(b.firmware) - order(a.firmware));
    return { groups: sorted, latest: known, total: known.length };
  };
  globalThis.consoleReports = { count, order, RESULTS };
  if (typeof document === 'undefined') return;

  const part = document.getElementById('console-reports');
  if (!part) return;
  const SHOWN = 6, CARDS = 6;
  const MARKS = { works: 'M3.5 8.5l3 3 6-7', partly: 'M8 3.5v5.5M8 12.2v.3', fails: 'M4 4l8 8M12 4l-8 8' };
  const make = (tag, name, ...inside) => {
    const one = document.createElement(tag);
    if (name) one.className = name;
    one.append(...inside.filter((child) => child !== null && child !== ''));
    return one;
  };
  const draw = (name, attributes, ...inside) => {
    const one = document.createElementNS('http://www.w3.org/2000/svg', name);
    for (const [key, value] of Object.entries(attributes)) one.setAttribute(key, value);
    one.append(...inside);
    return one;
  };
  const mark = (result) => draw('svg', { class: `rp-mark rp-${result}`, viewBox: '0 0 16 16', 'aria-hidden': 'true', focusable: 'false' }, draw('path', { d: MARKS[result] }));
  // Only our own discussions are ever linked from a report: PlayGuard's, and Bivouac's "works for me".
  const way = (address, inside) => {
    const ours = /^https:\/\/github\.com\/boreale-labs\/(PlayGuard|Bivouac)\/discussions\//.test(address);
    const one = make(ours ? 'a' : 'span', 'rp-name', inside);
    if (ours) { one.href = address; one.referrerPolicy = 'strict-origin'; }
    return one;
  };

  const show = ({ groups, latest, total }) => {
    const lang = document.documentElement.lang || 'en';
    const words = Object.fromEntries([...part.querySelector('.rp-words').content.querySelectorAll('[data-w]')].map((one) => [one.dataset.w, one.textContent]));
    const number = (value) => value.toLocaleString(lang);
    const filled = (key, value) => words[key].replace(/\{(n|version)\}/, () => value);
    const card = (group) => {
      const tally = make('ul', 'rp-tally', ...RESULTS.map((result) => {
        const many = group.reports.filter((one) => one.result === result).length;
        return make('li', many ? 'rp-row' : 'rp-row rp-zero', mark(result), make('span', '', words[result]), make('b', '', number(many)),
          draw('svg', { class: 'rp-bar', viewBox: '0 0 100 6', preserveAspectRatio: 'none', 'aria-hidden': 'true', focusable: 'false' },
            draw('rect', { class: 'rp-track', width: '100', height: '6' }), draw('rect', { class: `rp-${result}`, width: String(Math.round((100 * many) / group.reports.length)), height: '6' })));
      }));
      const one = make('li', 'rp-card', make('p', 'rp-head', make('b', '', NAMES[group.console]), make('span', '', filled('firmware', group.firmware))),
        make('p', 'rp-count', filled('count', number(group.reports.length))), tally,
        make('p', 'rp-changed', filled('changed', number(group.reports.filter((one) => one.tried === 'changed').length))), group.reports.length === 1 ? make('p', 'rp-one', words.one) : null);
      one.dataset.firmware = consoleReports.order(group.firmware);
      return one;
    };
    const line = (one) => {
      const written = new Date(one.at);
      const when = make('time', '', Number.isNaN(written.getTime()) ? '' : written.toLocaleDateString(lang, { dateStyle: 'medium' }));
      when.dateTime = String(one.at).slice(0, 10);
      const what = [NAMES[one.console], filled('firmware', one.firmware), `PlayGuard ${one.version}`,
        one.cfw ? `${one.console === 'switch2' ? 'kaiHEN' : 'Atmosphère'} ${one.cfw}` : ''].filter(Boolean).join(' · ');
      return make('li', '', mark(one.result), make('div', '',
        make('p', '', way(String(one.url), String(one.author)), String(one.author) === 'JigSawFr' ? make('span', 'rp-badge', words.author) : null, make('span', '', words[one.result]),
          one.tried === 'changed' ? make('span', 'rp-tried', words.tried) : null),
        make('p', 'rp-what', `${what} · `, when)));
    };
    const found = [];
    if (total) {
      found.push(make('ul', 'rp-cards', ...groups.slice(0, CARDS).map(card)));
      if (groups.length > CARDS) {
        found.push(make('details', 'rp-more', make('summary', '', filled('more', number(groups.slice(CARDS).reduce((n, g) => n + g.reports.length, 0)))),
          make('ul', 'rp-cards', ...groups.slice(CARDS).map(card))));
      }
      found.push(make('ul', 'rp-lines', ...latest.slice(0, SHOWN).map(line)));
    } else {
      found.push(make('p', 'rp-none', words.empty));
    }
    part.querySelector('.rp-found').replaceChildren(...found);
    part.hidden = false;

    // The check above: the reports on the firmware typed are picked out, and counted under its answer.
    const field = document.querySelector('.compat-check input');
    if (!field) return;
    const said = make('a', 'rp-typed');
    said.href = '#console-reports';
    field.closest('.compat-check').append(said);
    const pick = () => {
      const typed = /^\s*\d{1,2}(\.\d{1,2}){0,2}\s*$/.test(field.value) ? consoleReports.order([...field.value.trim().split('.'), 0, 0].slice(0, 3).join('.')) : -1;
      let many = 0;
      for (const one of part.querySelectorAll('.rp-card')) {
        const same = Number(one.dataset.firmware) === typed;
        one.classList.toggle('rp-picked', same);
        if (same) {
          many += groups.filter((g) => consoleReports.order(g.firmware) === typed && NAMES[g.console] === one.querySelector('b').textContent)[0].reports.length;
          const more = one.closest('details');
          if (more) more.open = true;
        }
      }
      said.textContent = many ? filled('typed', number(many)) : '';
    };
    field.addEventListener('input', pick);
    pick();
  };

  const read = async () => {
    try {
      const answer = await fetch(part.dataset.answers, { cache: 'no-cache', credentials: 'omit', referrerPolicy: 'no-referrer' });
      // Not written yet, out of reach, or a file this page cannot read: as if there were no such part.
      const found = answer.ok && consoleReports.count(await answer.json());
      if (!found) return;
      show(found);
      if (location.hash === '#console-reports') part.scrollIntoView();
    } catch { /* Out of reach: the same. */ }
  };
  read();
})();
