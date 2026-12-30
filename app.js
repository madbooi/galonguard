(() => {
  const SIM_MODES = {
    safe: {
      state: 'safe',
      heroReadout: '<strong>UV &amp; filtration active</strong> — 40W lamp · 0.8 NTU · 2,140h / 9,000h',
      deviceState: 'GREEN — UV & FILTRATION ACTIVE',
      uv: '40W',
      hours: '2,140',
      ntu: '0.8',
      flow: '4.2',
      depotTime: 'Depot #BLI-04 · Live 2s ago',
      explanation:
        'UV ballast is drawing normal current, lamp runtime is well within 9,000 hours, water clarity is below 2.0 NTU, and flow rate stays within UV dose limits.',
      qrVerdict: 'UV & Filtration Active',
      qrDetail: '40W UV on · 0.8 NTU clear · Signal 2s ago',
      qrNote: '<strong>Customer check:</strong> Inspect filling nozzle &amp; cap seal, and confirm monthly Kemenkes SLHS lab certificate on the wall.'
    },
    'uv-fail': {
      state: 'fault',
      heroReadout: '<strong>Maintenance alert</strong> — 0W ballast draw (or &gt;9,000h lamp)',
      deviceState: 'RED — UV BALLAST / LAMP LIFESPAN FAULT',
      uv: '0W',
      hours: '9,012',
      ntu: '0.9',
      flow: '4.1',
      depotTime: 'Depot #BLI-04 · Alert just now',
      explanation:
        'SCT-013 detected UV ballast power loss (or the onboard EEPROM timer passed the 9,000-hour germicidal lamp limit). Owner receives a private WhatsApp alert immediately.',
      qrVerdict: 'UV Maintenance Needed',
      qrDetail: 'UV ballast off or lamp past 9,000h · Flagged just now',
      qrNote: '<strong>Owner notified:</strong> Swap UV bulb or check ballast wiring instead of running blind for up to 29 days.'
    },
    turbid: {
      state: 'fault',
      heroReadout: '<strong>Clarity alert</strong> — 6.4 NTU cloudy water detected',
      deviceState: 'RED — HIGH TURBIDITY (&gt;2.0 NTU)',
      uv: '40W',
      hours: '2,140',
      ntu: '6.4',
      flow: '3.9',
      depotTime: 'Depot #BLI-04 · Alert just now',
      explanation:
        'Suspended sediment in the 1/2" inline manifold is blocking IR clarity. Cloudy water shields bacteria from UV-C even when the lamp is powered on.',
      qrVerdict: 'Filter Flush Needed',
      qrDetail: 'Clarity above 2.0 NTU · Flagged just now',
      qrNote: '<strong>Owner notified:</strong> Flush sediment cartridges and inspect source tank before refilling.'
    },
    unplugged: {
      state: 'offline',
      heroReadout: '<strong>Offline</strong> — No heartbeat signal for 3 hours',
      deviceState: 'OFFLINE — NO HEARTBEAT SIGNAL',
      uv: '--',
      hours: '--',
      ntu: '--',
      flow: '--',
      depotTime: 'Depot #BLI-04 · Last seen 3h ago',
      explanation:
        'Dead-man heartbeat protection: if a depot unplugs GalonGuard to hide a red fault, the public QR page automatically flips to Offline instead of showing a stale green badge.',
      qrVerdict: 'Monitor Offline',
      qrDetail: 'No live signal for 3 hours · Cannot verify UV status',
      qrNote: '<strong>Anti-tamper:</strong> Depots cannot fake an active green badge by unplugging the monitor.'
    }
  };

  const BOM_VIEWS = {
    prototype: {
      summary:
        'Built from off-the-shelf Tokopedia/Shopee parts in Indonesia for ~Rp 330,000 ($21) — zero expensive narrowband UV-C photodiodes required.',
      footnote:
        'Commercial v1 prices realistically for IP65 enclosures, humid Bali depot warranties, and free sensor swaps.',
      rows: [
        ['ESP32 DevKit', 'Wi-Fi AP + 9,000h lamp EEPROM counter', 'Rp 75,000', false],
        ['SCT-013 AC Current Clamp', 'Non-invasive UV ballast power detection', 'Rp 45,000', false],
        ['Optical Turbidity Sensor', 'Inline NTU clarity check (with 5V→3.3V divider)', 'Rp 125,000', false],
        ['YF-S201 Flow Sensor (1/2")', 'Hall-effect flow speed & UV dose check', 'Rp 40,000', false],
        ['WS2812B LED Ring + Fittings', '12-LED ring + breadboard + 1/2" PVC union', 'Rp 45,000', false],
        ['Total Bench Prototype BOM', 'Tokopedia & Shopee Indonesia', '~Rp 330,000 ($21)', true]
      ]
    },
    commercial: {
      summary:
        'Realistic commercial COGS (~$22–$26 including IP65 housing, PSU, and warranty reserve) supports either an $89 (Rp 1.4M) direct sale or a zero-CapEx Hardware-as-a-Service plan.',
      footnote:
        'HaaS (Rp 250k deposit + Rp 95k/mo) removes upfront risk for small depots and covers free hardware swaps in humid environments.',
      rows: [
        ['Scaled OEM Hardware + IP65 COGS', 'ESP32-C3 + CT clamp + inline turbidity/flow + IP65 housing + PSU', '~$22–$26 (Rp 350k–415k)', false],
        ['Direct Purchase Option', '94–97% below $1,500–$4,500 industrial UV monitors', '$89 (Rp 1,400,000)', false],
        ['HaaS Plan (Primary Go-To-Market)', 'Refundable Rp 250k deposit + live QR heartbeat + free swap warranty', 'Rp 95,000 / mo', false],
        ['Depot Payback (HaaS)', 'Covered by selling just 1 extra 19L galon/day (+Rp 150k/mo)', '< 1 month', true]
      ]
    }
  };

  const heroObserver = document.getElementById('hero-observer');
  const heroDiagram = document.getElementById('hero-diagram');
  const heroReadout = document.getElementById('hero-readout');
  const motionToggle = document.getElementById('motion-toggle');
  const simPanel = document.getElementById('sim-panel');
  const simDeviceState = document.getElementById('sim-device-state');
  const valUv = document.getElementById('val-uv');
  const valHours = document.getElementById('val-hours');
  const valNtu = document.getElementById('val-ntu');
  const valFlow = document.getElementById('val-flow');
  const qrDepotId = document.getElementById('qr-depot-id');
  const simExplanation = document.getElementById('sim-explanation');
  const qrVerdict = document.getElementById('qr-verdict');
  const qrDetail = document.getElementById('qr-detail');
  const qrNote = document.getElementById('qr-action-note');
  const simButtons = document.querySelectorAll('.sim-btn');

  function applySimMode(modeKey) {
    const mode = SIM_MODES[modeKey];
    if (!mode) return;

    if (heroObserver) heroObserver.dataset.state = mode.state;
    if (heroDiagram) {
      heroDiagram.dataset.state = mode.state;
      heroDiagram.dataset.mode = modeKey;
    }
    if (heroReadout) heroReadout.innerHTML = mode.heroReadout;
    if (simPanel) simPanel.dataset.state = mode.state;
    if (simDeviceState) simDeviceState.textContent = mode.deviceState;
    if (valUv) valUv.textContent = mode.uv;
    if (valHours) valHours.textContent = mode.hours;
    if (valNtu) valNtu.textContent = mode.ntu;
    if (valFlow) valFlow.textContent = mode.flow;
    if (qrDepotId) qrDepotId.textContent = mode.depotTime;
    if (simExplanation) simExplanation.textContent = mode.explanation;
    if (qrVerdict) qrVerdict.textContent = mode.qrVerdict;
    if (qrDetail) qrDetail.textContent = mode.qrDetail;
    if (qrNote) qrNote.innerHTML = mode.qrNote;

    simButtons.forEach((btn) => {
      btn.setAttribute('aria-pressed', String(btn.dataset.mode === modeKey));
    });
  }

  simButtons.forEach((btn) => {
    btn.addEventListener('click', () => applySimMode(btn.dataset.mode));
  });

  const bomRows = document.getElementById('bom-rows');
  const bomSummary = document.getElementById('bom-summary');
  const bomFootnote = document.getElementById('bom-footnote');
  const bomButtons = document.querySelectorAll('.toggle-btn');

  function applyBomView(viewKey) {
    const view = BOM_VIEWS[viewKey];
    if (!view || !bomRows) return;

    if (bomSummary) bomSummary.textContent = view.summary;
    if (bomFootnote) bomFootnote.textContent = view.footnote;

    bomRows.replaceChildren(
      ...view.rows.map(([item, spec, cost, highlight]) => {
        const tr = document.createElement('tr');
        if (highlight) tr.className = 'row-highlight';

        const th = document.createElement('th');
        th.scope = 'row';
        th.textContent = item;

        const tdSpec = document.createElement('td');
        tdSpec.textContent = spec;

        const tdCost = document.createElement('td');
        tdCost.textContent = cost;

        tr.append(th, tdSpec, tdCost);
        return tr;
      })
    );

    bomButtons.forEach((btn) => {
      btn.setAttribute('aria-pressed', String(btn.dataset.bom === viewKey));
    });
  }

  bomButtons.forEach((btn) => {
    btn.addEventListener('click', () => applyBomView(btn.dataset.bom));
  });

  if (motionToggle) {
    motionToggle.addEventListener('click', () => {
      const paused = document.body.classList.toggle('motion-paused');
      motionToggle.textContent = paused ? 'Play motion' : 'Pause motion';
    });
  }
})();
