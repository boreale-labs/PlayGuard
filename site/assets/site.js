// PlayGuard's website (site/README.md): the home page's evening and tour, the
// documentation's search and screenshots. The header is boreale-site's
// chrome.js; the language chosen in its menu, its lang.js.
'use strict';

(function () {
  // "Plan an evening": the limit, the extra time and the bedtime move the
  // end of play on its arc (site_home.py draws the evening it starts with).
  const plan = document.querySelector('.plan');
  if (plan) {
    const from = Number(plan.dataset.from);
    const span = Number(plan.dataset.to) - from;
    const start = Number(plan.dataset.start);
    const limit = plan.querySelector('#plan-limit');
    const bed = plan.querySelector('#plan-bed');
    const lang = document.documentElement.lang;
    const clock = new Intl.DateTimeFormat(lang, { hour: 'numeric', minute: '2-digit', timeZone: 'UTC' });
    const time = (minutes) => clock.format(new Date(minutes * 60000));
    const unit = (n, name) => new Intl.NumberFormat(lang, { style: 'unit', unit: name, unitDisplay: 'short' }).format(n);
    const length = (minutes) => [minutes >= 60 && unit(Math.floor(minutes / 60), 'hour'), minutes % 60 && unit(minutes % 60, 'minute')]
      .filter(Boolean).join(' ');
    const turn = (mark, minutes) => mark.setAttribute('transform',
      mark.getAttribute('transform').replace(/^rotate\([^ ]+/, `rotate(${((minutes - from) / span) * 180}`));
    const text = (selector, value) => {
      for (const e of plan.querySelectorAll(selector)) if (e.textContent !== value) e.textContent = value;
    };
    const show = () => {
      const played = Number(limit.value) + Number(plan.elements.extra.value);
      const bedtime = Number(bed.value);
      const end = Math.min(start + played, bedtime);
      plan.querySelector('.plan-play').setAttribute('stroke-dasharray', `${end - start} ${span * 2}`);
      turn(plan.querySelector('.plan-now'), end);
      turn(plan.querySelector('.plan-bed'), bedtime);
      plan.classList.toggle('by-bed', bedtime < start + played);
      text('.plan-time', time(end));
      text('.plan-why', bedtime < start + played ? plan.dataset.byBed : plan.dataset.byLimit);
      for (const [field, value] of [[limit, length(Number(limit.value))], [bed, time(bedtime)]]) {
        field.parentElement.querySelector('output').textContent = value;
        field.setAttribute('aria-valuetext', value);
        field.style.setProperty('--at', `${((field.value - field.min) / (field.max - field.min)) * 100}%`);
      }
    };
    for (const hour of plan.querySelectorAll('.plan-hours text')) {
      hour.textContent = new Intl.DateTimeFormat(lang, { hour: 'numeric', timeZone: 'UTC' }).format(new Date(hour.dataset.minutes * 60000));
    }
    for (const field of plan.querySelectorAll('input')) field.disabled = false;
    // "+1 h", as PlayGuard writes it.
    for (const extra of plan.elements.extra) {
      if (extra.value !== '0') extra.nextElementSibling.textContent = `+${length(Number(extra.value))}`;
    }
    plan.addEventListener('input', show);
    plan.addEventListener('change', () => window.borealeCount?.('plan'), { once: true });   // tried, not what was set
    plan.addEventListener('submit', (e) => e.preventDefault());
    show();
  }

  // The tour over the page, fetched only then; without this script, its link
  // opens the video.
  const tour = document.querySelector('.tour');
  if (tour && typeof tour.showModal === 'function') {
    const video = tour.querySelector('video');
    document.querySelector('.tour-open').addEventListener('click', (e) => {
      if (e.metaKey || e.ctrlKey || e.shiftKey) return;
      e.preventDefault();
      window.borealeCount?.('watch', 'tour');
      if (!video.src) video.src = e.currentTarget.href;
      tour.showModal();
      video.play().catch(() => {});
    });
    tour.querySelector('.tour-close').addEventListener('click', () => tour.close());
    tour.addEventListener('click', (e) => { if (e.target === tour) tour.close(); });
    tour.addEventListener('close', () => video.pause());
  }

  // A table wider than its column scrolls on its own: reachable with the
  // keyboard (Tab, then the arrows) while it does.
  const tables = [...document.querySelectorAll('.table')];
  const scrollable = () => {
    for (const t of tables) {
      if (t.scrollWidth > t.clientWidth + 1) t.tabIndex = 0;
      else t.removeAttribute('tabindex');
    }
  };
  if (tables.length) {
    addEventListener('resize', scrollable);
    scrollable();
  }

  // Dates (a release's) as the page's language writes them.
  for (const time of document.querySelectorAll('time[datetime]')) {
    const date = new Date(`${time.dateTime}T12:00:00`);
    if (!Number.isNaN(date.getTime())) {
      try {
        time.textContent = new Intl.DateTimeFormat(document.documentElement.lang, { dateStyle: 'long' }).format(date);
      } catch { /* the ISO date stays */ }
    }
  }

  // A link to a question or an older release opens it; a translated page's
  // section answers to its English anchor too (data-en: the app's links).
  const reveal = () => {
    let target = null, english = false;
    try {
      const id = location.hash ? decodeURIComponent(location.hash.slice(1)) : '';
      target = id ? document.getElementById(id) : null;
      if (id && !target) {
        target = document.querySelector(`[data-en="${CSS.escape(id)}"]`);
        english = !!target;
      }
    } catch { /* a bad address */ }
    const folded = target?.closest('details');
    const opened = folded && !folded.open;
    if (opened) folded.open = true;
    if (opened || english) target.scrollIntoView();
  };
  addEventListener('hashchange', reveal);
  reveal();

  // A screenshot larger (the documentation's): the others of
  // its row with the arrows or a swipe, down or Esc to close.
  const box = document.querySelector('.lightbox');
  if (box && typeof box.showModal === 'function') {
    const big = box.querySelector('img');
    const caption = box.querySelector('figcaption');
    const back = box.querySelector('.lightbox-prev');
    const forward = box.querySelector('.lightbox-next');
    let group = [];
    let at = 0;
    const show = () => {
      const figure = group[at];
      const img = figure.querySelector('img');
      big.src = img.currentSrc || img.src;
      big.alt = img.alt;
      caption.textContent = figure.querySelector('figcaption')?.textContent || '';
      back.hidden = at === 0;
      forward.hidden = at === group.length - 1;
    };
    const step = (by) => { if (group[at + by]) { at += by; show(); } };
    const open = (figure) => {
      group = [...figure.parentElement.children].filter((f) => f.tagName === 'FIGURE');
      at = group.indexOf(figure);
      show();
      box.showModal();
    };
    document.addEventListener('click', (e) => {
      const figure = e.target.closest('.shots figure');
      if (!figure || !e.target.closest('img') || e.metaKey || e.ctrlKey || e.shiftKey) return;
      e.preventDefault();
      open(figure);
    });
    // The documentation's screenshots are not links: a key opens them too.
    for (const img of document.querySelectorAll('.shots img')) {
      img.tabIndex = 0;
      img.setAttribute('role', 'button');
      img.addEventListener('keydown', (e) => {
        if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); open(img.closest('figure')); }
      });
    }
    back.addEventListener('click', () => step(-1));
    forward.addEventListener('click', () => step(1));
    box.querySelector('.lightbox-close').addEventListener('click', () => box.close());
    // A touch beside the screenshot closes it.
    box.addEventListener('click', (e) => { if (e.target === box || e.target.tagName === 'FIGURE') box.close(); });
    box.addEventListener('keydown', (e) => {
      if (e.key === 'ArrowLeft') step(-1);
      if (e.key === 'ArrowRight') step(1);
    });
    let touch = null;
    box.addEventListener('touchstart', (e) => { touch = e.touches.length === 1 ? e.touches[0] : null; }, { passive: true });
    box.addEventListener('touchend', (e) => {
      if (!touch) return;
      const dx = e.changedTouches[0].clientX - touch.clientX;
      const dy = e.changedTouches[0].clientY - touch.clientY;
      touch = null;
      if (Math.abs(dx) > 50 && Math.abs(dx) > Math.abs(dy)) step(dx < 0 ? 1 : -1);
      else if (dy > 80) box.close();
    });
  }

  // A copy button on each block of code (a path, a config.json).
  const prose = document.querySelector('.prose[data-copy]');
  if (prose && navigator.clipboard) {
    for (const pre of prose.querySelectorAll('pre')) {
      const button = document.createElement('button');
      button.type = 'button';
      button.className = 'copy';
      button.textContent = prose.dataset.copy;
      button.addEventListener('click', () => {
        navigator.clipboard.writeText(pre.querySelector('code')?.textContent ?? pre.textContent).then(() => {
          window.borealeCount?.('copy', pre.closest('[id]')?.id);
          button.textContent = prose.dataset.copied;
          setTimeout(() => { button.textContent = prose.dataset.copy; }, 1500);
        }, () => {});
      });
      pre.classList.add('has-copy');
      pre.append(button);
    }
  }

  // Printed: every folded part open (the questions, a page's details).
  addEventListener('beforeprint', () => {
    for (const d of document.querySelectorAll('details:not(.toc-mobile)')) d.open = true;
  });

  // The compatibility page's check: what PlayGuard does on the firmware typed.
  const check = document.querySelector('.compat-check');
  if (check) {
    const field = check.querySelector('input');
    const result = check.querySelector('.compat-result');
    const parse = (v) => (/^\s*(\d{1,2})(?:\.(\d{1,2}))?(?:\.(\d{1,2}))?\s*$/.exec(v) || []).slice(1).map((n) => Number(n || 0));
    const order = ([a, b, c]) => a * 10000 + b * 100 + c;
    const min = order(parse(check.dataset.min));
    const max = order(parse(check.dataset.max));
    // The newest firmware the next version supports, when the release does not.
    const next = check.dataset.next ? order(parse(check.dataset.next)) : max;
    field.addEventListener('input', () => {
      const v = parse(field.value);
      result.className = 'compat-result';
      if (!field.value.trim()) { result.textContent = ''; return; }
      if (!v.length) { result.textContent = check.dataset.invalid; return; }
      const n = order(v);
      const [text, kind] = n > next ? [check.dataset.newer, 'warn'] : n > max ? [check.dataset.coming, 'warn'] : n < min ? [check.dataset.noTimer, 'warn'] : [check.dataset.full, 'ok'];
      result.textContent = text;
      result.classList.add(kind);
    });
    // Counted once typed (umami.js): the firmware asked for, a version and nothing else.
    field.addEventListener('change', () => {
      const v = parse(field.value);
      if (v.length) window.borealeCount?.('firmware', v.join('.'));
    });
    check.hidden = false;
  }

  // The changelog: what changed since the version typed (a console's), the
  // releases after it shown and open, the others hidden.
  const since = document.querySelector('.since');
  if (since) {
    const field = since.querySelector('input');
    const result = since.querySelector('.since-result');
    const parse = (v) => (/^\s*v?(\d{1,3})(?:\.(\d{1,3}))?(?:\.(\d{1,3}))?\s*$/i.exec(v) || []).slice(1).map((n) => Number(n || 0));
    const order = ([a, b, c]) => a * 1e6 + b * 1e3 + c;
    const releases = [...document.querySelectorAll('[data-version]')];
    const older = document.getElementById('older');
    const latest = Math.max(...releases.map((r) => order(parse(r.dataset.version))));
    field.addEventListener('input', () => {
      const v = parse(field.value);
      const known = v.length && order(v) <= latest;
      let after = 0;
      for (const r of releases) {
        const newer = !known || order(parse(r.dataset.version)) > order(v);
        r.hidden = !newer;
        if (newer && known) after++;
        if (r.tagName === 'DETAILS') r.open = Boolean(known && newer);
      }
      if (older) older.hidden = Boolean(known) && !releases.some((r) => r.tagName === 'DETAILS' && !r.hidden);
      result.textContent = !field.value.trim() ? '' : !known ? since.dataset.unknown
        : after ? since.dataset.many.replace('{n}', after) : since.dataset.latest;
    });
    // Counted once chosen (umami.js): the version, when it is one of ours.
    field.addEventListener('change', () => {
      const v = parse(field.value);
      if (v.length && order(v) <= latest) window.borealeCount?.('since', v.join('.'));
    });
    since.hidden = false;
  }

  // On a phone, the documentation's pages are a row to scroll: this one in view.
  const current = document.querySelector('.doc-nav [aria-current]');
  const pages = current?.closest('.doc-list');
  if (pages && pages.scrollWidth > pages.clientWidth) {
    pages.scrollLeft = current.offsetLeft - (pages.clientWidth - current.offsetWidth) / 2;
  }

  // The documentation's search: docs/search.json (the language's pages, a
  // section an entry), fetched on the first key. Every word typed must be in
  // the section; one in its heading counts more.
  const search = document.querySelector('.doc-search');
  if (search) {
    const input = search.querySelector('input');
    const list = search.querySelector('.doc-results');
    const indexUrl = new URL(input.dataset.index, location.href);
    let index = null;
    const fold = (s) => s.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g, '');
    // A text with the words found in it marked, accents or not.
    const marked = (tag, text, words) => {
      const el = document.createElement(tag);
      let folded = '';
      const from = [];
      for (let i = 0; i < text.length; i++) {
        const f = fold(text[i]);
        folded += f;
        for (let k = 0; k < f.length; k++) from.push(i);
      }
      const spans = [];
      for (const w of words) {
        for (let at = folded.indexOf(w); at >= 0; at = folded.indexOf(w, at + w.length)) {
          spans.push([from[at], from[at + w.length - 1] + 1]);
        }
      }
      spans.sort((a, b) => a[0] - b[0]);
      let done = 0;
      for (const [start, end] of spans) {
        if (start < done) continue;
        el.append(text.slice(done, start));
        const m = document.createElement('mark');
        m.textContent = text.slice(start, end);
        el.append(m);
        done = end;
      }
      el.append(text.slice(done));
      return el;
    };
    const show = () => {
      const words = fold(input.value).split(/\s+/).filter(Boolean);
      list.replaceChildren();
      list.hidden = !words.length || !index;
      if (list.hidden) return;
      const hits = [];
      for (const e of index) {
        const heading = fold(`${e.p} ${e.h}`);
        const text = fold(e.t);
        if (!words.every((w) => heading.includes(w) || text.includes(w))) continue;
        hits.push([words.reduce((n, w) => n + (heading.includes(w) ? 3 : 1), 0), e, text.indexOf(words[0])]);
      }
      input.dataset.audienceFound = hits.length;
      hits.sort((a, b) => b[0] - a[0]);
      for (const [, e, at] of hits.slice(0, 8)) {
        const a = document.createElement('a');
        a.href = new URL(`../${e.u}`, indexUrl).href;
        const title = marked('strong', e.h ? `${e.p} › ${e.h}` : e.p, words);
        const from = Math.max(0, at - 40);
        const extract = marked('span', (from ? '…' : '') + e.t.slice(from, from + 120) + '…', words);
        a.append(title, extract);
        const li = document.createElement('li');
        li.append(a);
        list.append(li);
      }
      if (!hits.length) {
        const li = document.createElement('li');
        li.className = 'none';
        li.textContent = input.dataset.none;
        list.append(li);
      }
    };
    input.addEventListener('input', () => {
      if (index) return show();
      fetch(indexUrl).then((r) => r.json()).then((data) => { index = data; show(); }).catch(() => {});
    });
    input.addEventListener('keydown', (e) => {
      if (e.key === 'Escape') { input.value = ''; show(); }
      if (e.key === 'Enter') list.querySelector('a')?.click();
      if (e.key === 'ArrowDown') { e.preventDefault(); list.querySelector('a')?.focus(); }
    });
    // Up and down through the results, back to the box from the first.
    list.addEventListener('keydown', (e) => {
      const links = [...list.querySelectorAll('a')];
      const i = links.indexOf(document.activeElement);
      if (i < 0) return;
      if (e.key === 'ArrowDown' && links[i + 1]) { e.preventDefault(); links[i + 1].focus(); }
      if (e.key === 'ArrowUp') { e.preventDefault(); (links[i - 1] || input).focus(); }
      if (e.key === 'Escape') { input.focus(); }
    });
    // Closed when one leaves it (a phone shows the results over the page).
    document.addEventListener('click', (e) => { if (!search.contains(e.target)) list.hidden = true; });
    input.addEventListener('focus', () => { if (input.value.trim() && index) show(); });
    // / searches, as on many sites, unless one is typing somewhere.
    document.addEventListener('keydown', (e) => {
      if (e.key !== '/' || e.metaKey || e.ctrlKey || e.altKey) return;
      if (e.target.closest('input, textarea, select, [contenteditable]')) return;
      e.preventDefault();
      input.focus();
    });
    search.hidden = false;
  }
})();
