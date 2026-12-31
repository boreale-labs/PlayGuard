// PlayGuard's website (site/README.md): the home page's evening and tour, and
// the compatibility page's check. What the apps' sites share (the
// documentation's search, screenshots and copy buttons, the changelog) is
// boreale-site's product.js; the header, its chrome.js.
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
})();
