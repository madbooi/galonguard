(() => {
  const SIM_MODES = {
    safe: {
      state: 'safe',
      heroReadout: '<strong>Safe to dispense</strong> — 84 uW/cm² UV-C · 0.8 NTU',
      deviceState: 'GREEN — STERILIZING',
      uv: '84',
      ntu: '0.8',
      flow: '4.2',
      time: 'Live · 2s ago',
      explanation:
        'UV-C irradiance exceeds the germicidal threshold and water clarity is below 2.0 NTU. The depot LED ring stays green and the public QR page shows verified status.',
      qrVerdict: 'Verified Safe',
      qrDetail: 'UV-C active · Clear flow · Updated 2s ago',
      qrNote: 'Customer scans the sticker on the glass counter before paying Rp 5,000.'
    },
    'uv-fail': {
      state: 'fault',
      heroReadout: '<strong>Stop — UV-C fault</strong> — 9 uW/cm² UV-C · 0.9 NTU',
      deviceState: 'RED — UV-C LAMP FAULT',
      uv: '9',
      ntu: '0.9',
      flow: '4.1',
      time: 'Alert · just now',
      explanation:
        'The UV lamp still glows faint visible blue to the naked eye, but germicidal 254nm output collapsed below safe levels. GalonGuard turns red immediately and warns the owner to replace the bulb.',
      qrVerdict: 'Check Maintenance',
      qrDetail: 'UV-C output below safe threshold · Flagged just now',
      qrNote: 'Owner gets alerted immediately instead of waiting up to 29 days for the next lab test.'
    },
    turbid: {
      state: 'fault',
      heroReadout: '<strong>Stop — Cloudy water</strong> — 31 uW/cm² UV-C · 6.4 NTU',
      deviceState: 'RED — HIGH TURBIDITY / FOULED SLEEVE',
      uv: '31',
      ntu: '6.4',
      flow: '3.9',
      time: 'Alert · just now',
      explanation:
        'Suspended sediment or mineral scale on the quartz sleeve is blocking UV-C penetration. GalonGuard flags the depot to clean the sleeve and flush sediment cartridges.',
      qrVerdict: 'Filter Check Needed',
      qrDetail: 'Water clarity above 2.0 NTU · Flagged just now',
      qrNote: 'Prevents untreated cloudy water from being dispensed into 19L household galons.'
    }
  };

  const BOM_VIEWS = {
    prototype: {
      summary:
        'Built from off-the-shelf Tokopedia parts in Indonesia for ~Rp 350,000 ($22) to prove the hardware loop before manufacturing.',
      footnote:
        'Prototype funded by local web design revenue — zero external investor dependency.',
      rows: [
        ['ESP32 DevKit', 'Wi-Fi microcontroller + web telemetry', 'Rp 75,000', false],
        ['GUVA-S12SD UV Sensor', '240–370nm photodiode (bench proof-of-concept)', 'Rp 42,000', false],
        ['Optical Turbidity Sensor', 'Inline NTU cloudiness detection', 'Rp 135,000', false],
        ['YF-S201 Flow Sensor', 'Hall-effect water flow verification', 'Rp 48,000', false],
        ['LED Ring + PVC Test Pipe', 'Green/Red status ring + light-tight hood', 'Rp 50,000', false],
        ['Total Bench Prototype BOM', 'Self-funded build · Tokopedia Indonesia', '~Rp 350,000 ($22)', true]
      ]
    },
    commercial: {
      summary:
        'Target commercial v1 swaps to a narrowband 254nm AlGaN/SiC UV-C photodiode and injection-molded clamp at ~$15 OEM BOM, retailing at ~$45 (Rp 720,000).',
      footnote:
        'Depot payback under 2 weeks if verified trust wins just 4 extra 19L refills per day (+Rp 20,000/day).',
      rows: [
        ['Target OEM Hardware BOM', 'ESP32-C3 + 254nm AlGaN/SiC photodiode + inline turbidity/flow', '~$15 (Rp 240k)', false],
        ['Target Retail Hardware Price', 'Snap-on collar + clamp + power adapter (95%+ below incumbents)', '~$45 (Rp 720k)', false],
        ['Live QR Trust Subscription', 'Hosted live status page + depot WhatsApp fault alerts', 'Rp 30,000 / mo', false],
        ['Gross Hardware Margin', 'Direct depot & equipment distributor channel', '~67%', true]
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
  const valNtu = document.getElementById('val-ntu');
  const valFlow = document.getElementById('val-flow');
  const valTime = document.getElementById('val-time');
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
    if (valNtu) valNtu.textContent = mode.ntu;
    if (valFlow) valFlow.textContent = mode.flow;
    if (valTime) valTime.textContent = mode.time;
    if (simExplanation) simExplanation.textContent = mode.explanation;
    if (qrVerdict) qrVerdict.textContent = mode.qrVerdict;
    if (qrDetail) qrDetail.textContent = mode.qrDetail;
    if (qrNote) qrNote.textContent = mode.qrNote;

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
