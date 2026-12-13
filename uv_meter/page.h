// =============================================================
//  page.h - web page shown on the phone (GENERATED FILE - do not edit)
//  Source: web/index.html  ->  regenerate with tools/build_page.ps1
// =============================================================
#pragma once

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="ko"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="UV 측정기">
<meta name="theme-color" content="#0f172a">
<title>UV 측정기</title>
<style>
:root{--c:#22c55e}
*{box-sizing:border-box;margin:0}
html{word-break:keep-all;overflow-wrap:break-word}
body{font-family:-apple-system,system-ui,sans-serif;background:#0f172a;color:#e2e8f0;min-height:100vh;display:flex;flex-direction:column;align-items:center;padding:calc(20px + env(safe-area-inset-top)) 16px 32px;-webkit-tap-highlight-color:transparent}
.wrap{width:100%;max-width:380px;display:flex;flex-direction:column;align-items:center}
.top{width:100%;display:flex;justify-content:space-between;align-items:center;font-size:12px;color:#94a3b8}
.top h1{font-size:14px;font-weight:600;letter-spacing:.15em;color:#94a3b8}
.dot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#22c55e;margin-right:6px;vertical-align:middle}
.dot.off{background:#ef4444}
.card{margin-top:14px;background:#1e293b;border-radius:16px;padding:16px;width:100%}
.hero{display:flex;align-items:center;gap:16px}
.ring{position:relative;width:140px;height:140px;flex:none}
.ring svg{transform:rotate(-90deg)}
.fg{transition:stroke-dashoffset .6s,stroke .6s}
.val{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center}
.num{font-size:56px;font-weight:700;line-height:1;color:var(--c);transition:color .6s}
.lbl{font-size:12px;color:#94a3b8;margin-top:4px}
.side{flex:1;min-width:0}
.level{font-size:24px;font-weight:700;color:var(--c);transition:color .6s}
.cmp{font-size:12px;color:#64748b;margin-top:2px}
.wxs{display:flex;align-items:center;gap:8px;margin-top:12px}
.wxs .ic{font-size:30px;line-height:1}
.wxs .t{font-size:28px;font-weight:700}
.side .d{font-size:13px;color:#94a3b8;margin-top:2px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.seg{display:flex;background:#0f172a;border-radius:10px;padding:3px;margin-top:12px;width:100%}
.seg button{flex:1;border:0;background:transparent;color:#94a3b8;padding:7px 4px;border-radius:8px;font-size:13px;font-weight:600;cursor:pointer}
.seg button.on{background:#334155;color:#e2e8f0}
.tip{margin-top:12px;font-size:15px;line-height:1.5;text-align:center;color:#cbd5e1}
.warn{margin-top:12px;background:#451a03;border:1px solid #b45309;color:#fde68a;border-radius:12px;padding:12px 14px;font-size:14px;line-height:1.5;width:100%;display:none}
.chips{display:flex;flex-wrap:wrap;gap:6px;justify-content:center;margin-top:12px}
.chip{background:#1e293b;border:1px solid #334155;border-radius:999px;padding:5px 11px;font-size:13px}
.card .chip{background:#0f172a}
.scale{display:flex;gap:4px;margin-top:16px;width:100%}
.scale div{flex:1;height:6px;border-radius:3px}
.sl{display:flex;justify-content:space-between;width:100%;font-size:11px;color:#64748b;margin-top:5px}
.ch{display:flex;justify-content:space-between;align-items:center;font-size:13px;color:#94a3b8;margin-bottom:10px;gap:8px}
.ch b{color:#e2e8f0;font-size:15px;font-weight:600}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.stat{background:#0f172a;border-radius:12px;padding:12px}
.stat .k{font-size:12px;color:#94a3b8}
.stat .v{font-size:20px;font-weight:700;margin-top:4px}
.stat .s{font-size:11px;color:#64748b;margin-top:2px}
.bar{height:8px;background:#0f172a;border-radius:4px;overflow:hidden;margin-top:8px}
.bar i{display:block;height:100%;width:0;background:var(--c);border-radius:4px;transition:width .6s}
.btn{appearance:none;border:0;border-radius:12px;padding:12px;width:100%;font-size:15px;font-weight:600;background:#334155;color:#e2e8f0;margin-top:10px;cursor:pointer}
.btn:disabled{opacity:.4}
.btn.pri{background:var(--c);color:#0f172a}
.btn.sm{width:auto;padding:6px 10px;font-size:12px;margin:0;background:#0f172a;color:#94a3b8;font-weight:500;white-space:nowrap}
.row2{display:flex;gap:8px}
.row2 .btn{flex:1}
.muted{font-size:12px;color:#64748b;line-height:1.5}
.outfit{font-size:17px;font-weight:600;line-height:1.5}
.items{display:flex;flex-wrap:wrap;gap:6px;margin-top:10px}
.due{color:#f97316;font-weight:700}
canvas{width:100%;display:block}
#map{height:280px;border-radius:12px;overflow:hidden;background:#0f172a}
.cities{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
.cities button{border:1px solid #334155;background:#0f172a;color:#e2e8f0;border-radius:999px;padding:6px 12px;font-size:13px;cursor:pointer}
.switch{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-top:12px;font-size:14px}
.switch input{width:20px;height:20px}
.foot{margin-top:18px;text-align:center}
.src{font-size:11px;color:#64748b;line-height:1.5}
.src a{color:#94a3b8}
.demo{margin-top:24px;width:100%;max-width:380px;border:1px dashed #475569;border-radius:16px;padding:14px;font-size:13px;color:#94a3b8}
.demo b{color:#e2e8f0;font-weight:600}
.demo input[type=range]{width:100%;margin:8px 0 4px}
.demo label{display:flex;align-items:center;gap:8px;margin-top:8px;cursor:pointer}
</style></head><body><div class="wrap">

<div class="top"><span><span class="dot" id="st"></span><span id="stt">연결 중</span></span><h1>UV METER</h1><span id="clock"></span></div>

<!-- 첫 화면: 자외선 + 날씨 -->
<div class="card">
 <div class="hero">
  <div class="ring">
   <svg width="140" height="140">
    <circle cx="70" cy="70" r="60" fill="none" stroke="#0f172a" stroke-width="11"/>
    <circle id="arc" class="fg" cx="70" cy="70" r="60" fill="none" stroke="#22c55e" stroke-width="11"
     stroke-linecap="round" stroke-dasharray="377" stroke-dashoffset="377"/>
   </svg>
   <div class="val"><div class="num" id="uv">-</div><div class="lbl" id="uvl">UV 지수</div></div>
  </div>
  <div class="side">
   <div class="level" id="lv">연결 중</div>
   <div class="cmp" id="cmp">-</div>
   <div class="wxs"><span class="ic" id="wic">🌐</span><span class="t" id="wt">-</span></div>
   <div class="d" id="wd">날씨 불러오는 중</div>
   <div class="d" id="wpop2"></div>
   <div class="src">날씨 <a href="https://open-meteo.com/">Open-Meteo.com</a></div>
  </div>
 </div>
 <button class="btn" id="locnote" style="display:none;font-size:13px;padding:9px">📍 아직 위치를 안 정했어요 (지금은 서울 기준) · 눌러서 정하기</button>
 <div class="seg"><button id="mAdj" class="on">보정값</button><button id="mRaw">원본</button></div>
 <div class="muted" id="modeTip" style="margin-top:8px;text-align:center"></div>
</div>
<div class="warn" id="warn"></div>
<div class="tip" id="tip">잠시만 기다려 주세요</div>
<div class="chips" id="chips"></div>

<!-- 옷차림 -->
<div class="card">
 <div class="ch"><b>👕 오늘의 옷차림</b><span id="ofeel"></span></div>
 <div class="outfit" id="of">-</div>
 <div class="items" id="ofi"></div>
 <div class="src" style="margin-top:8px">체감온도·비 확률: <a href="https://open-meteo.com/">Open-Meteo.com</a></div>
</div>

<!-- 시간별 UV 예보 -->
<div class="card">
 <div class="ch"><b>☀️ 오늘 시간별 UV 예보</b><span id="sunset"></span></div>
 <div style="font-size:14px;margin-bottom:10px" id="strong">-</div>
 <canvas id="hc" style="height:110px"></canvas>
 <div class="src" style="margin-top:6px">UV 예보·일출·일몰: <a href="https://open-meteo.com/">Open-Meteo.com</a></div>
</div>

<div class="scale"><div style="background:#22c55e"></div><div style="background:#eab308"></div><div style="background:#f97316"></div><div style="background:#ef4444"></div><div style="background:#a855f7"></div></div>
<div class="sl"><span>낮음 0-2</span><span>보통 3-5</span><span>높음 6-7</span><span>매우높음 8-10</span><span>위험 11+</span></div>

<!-- 오늘 기록 -->
<div class="card">
 <div class="ch"><b>오늘의 자외선</b><button class="btn sm" id="reset">기록 초기화</button></div>
 <div class="grid">
  <div class="stat"><div class="k">오늘 최고</div><div class="v" id="mx">-</div><div class="s" id="mxt">아직 기록 없음</div></div>
  <div class="stat"><div class="k">받은 자외선 양</div><div class="v" id="dose">0.0</div><div class="s">SED (참고값)</div></div>
 </div>
 <div class="bar"><i id="doseb"></i></div>
 <div class="muted" style="margin-top:6px" id="dosetip">보통 피부는 약 2~3 SED부터 붉어질 수 있어요.</div>
 <div class="muted" style="margin-top:4px">이 페이지를 열어 둔 동안만 쌓여요. 기록은 보정값 기준이에요.</div>
</div>

<!-- 선크림 타이머 -->
<div class="card">
 <div class="ch"><b>🧴 선크림 타이머</b><span id="suns">-</span></div>
 <div class="bar"><i id="sunb"></i></div>
 <button class="btn pri" id="sunbtn">방금 선크림 발랐어요</button>
 <div class="muted" style="margin-top:8px">밖에 있을 땐 2시간마다 다시 바르는 게 좋아요.</div>
</div>

<!-- 날씨 자세히 + 위치 -->
<div class="card">
 <div class="ch"><b>날씨 자세히</b><button class="btn sm" id="locbtn">📍 -</button></div>
 <div id="locpanel" style="display:none;margin-bottom:12px">
  <button class="btn pri" id="gpsbtn" style="margin:0 0 10px">📍 내 위치 자동으로 (GPS)</button>
  <div class="muted" style="margin-bottom:10px">GPS 페이지에 잠깐 다녀와요. 핫스팟 인터넷이 켜져 있어야 해요.<br>또는 아래 지도에서 직접 골라도 돼요.</div>
  <div id="mapbox" style="display:none">
   <div id="map"></div>
   <div class="muted" id="mapmsg" style="margin-top:8px">지도에서 원하는 곳을 눌러 주세요.</div>
   <div class="row2"><button class="btn" id="mapno">닫기</button><button class="btn pri" id="mapok" disabled>이 위치로 정하기</button></div>
  </div>
  <div id="mapfail" style="display:none">
   <div class="muted">지도를 불러오지 못했어요. 핫스팟 인터넷이 켜져 있는지 확인해 주세요. 우선 가까운 도시를 골라도 돼요.</div>
   <div class="cities" id="cities"></div>
  </div>
  <div class="muted" id="maploading">지도 불러오는 중…</div>
 </div>
 <div class="grid">
  <div class="stat"><div class="k">최고 / 최저</div><div class="v" id="wmm">-</div></div>
  <div class="stat"><div class="k">비 올 확률</div><div class="v" id="wpop">-</div></div>
  <div class="stat"><div class="k">예보 UV (지금)</div><div class="v" id="wuv">-</div><div class="s" id="wuvc"></div></div>
  <div class="stat"><div class="k">예보 UV (오늘 최고)</div><div class="v" id="wuvm">-</div></div>
 </div>
 <div class="muted" style="margin-top:8px" id="wsrc"></div>
 <div class="src" style="margin-top:4px">날씨 <a href="https://open-meteo.com/">Open-Meteo.com</a> · 동네 이름 © <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors</div>
</div>

<!-- 최근 1분 -->
<div class="card">
 <div class="ch"><b>최근 1분</b><span id="mv">- mV</span></div>
 <canvas id="cv" style="height:80px"></canvas>
</div>

<!-- 센서 설정 -->
<div class="card">
 <div class="ch"><b>⚙️ 센서 설정</b></div>
 <div style="font-size:14px;font-weight:600">해 높이 보정</div>
 <div class="muted" style="margin-top:4px">이 센서는 피부를 태우는 UVB만 따로 재지 못해요. 해가 낮은 아침·저녁·겨울엔 UVB가 크게 줄어서, 해 높이에 맞춰 값을 줄이거나 늘려요.</div>
 <div class="grid" style="margin-top:10px">
  <div class="stat"><div class="k">지금 해 높이</div><div class="v" id="elev">-</div></div>
  <div class="stat"><div class="k">보정 배율</div><div class="v" id="gain">-</div><div class="s" id="gainsub"></div></div>
 </div>

 <div style="font-size:14px;font-weight:600;margin-top:16px">예보와 맞추기</div>
 <div class="muted" style="margin-top:4px">맑은 날 한낮에 센서를 하늘로 향하고 누르면, 내 센서를 예보(맑은 하늘 기준)에 맞춰요. 한 번만 하면 돼요.</div>
 <div class="row2"><button class="btn" id="calbtn" disabled>지금 맞추기</button><button class="btn" id="calreset">초기화</button></div>
 <div class="muted" style="margin-top:6px" id="calmsg"></div>

 <div style="font-size:14px;font-weight:600;margin-top:16px">영점 맞추기</div>
 <div class="muted" style="margin-top:4px">센서를 손가락으로 꼭 가리고 누르세요. 빛이 없을 때 나오는 값을 0으로 맞춰요.</div>
 <div class="row2"><button class="btn" id="zerobtn">영점 맞추기</button><button class="btn" id="zeroreset">초기화</button></div>
 <div class="muted" style="margin-top:6px" id="zeromsg"></div>
</div>

<div class="foot muted">이 기기의 값은 공장 보정이 안 된 센서의 참고용 측정값이에요.<br>
 <span class="src">
 날씨 정보: <a href="https://open-meteo.com/">Open-Meteo.com</a>, <a href="https://creativecommons.org/licenses/by/4.0/">CC BY 4.0</a> 라이선스.
 화면에는 값을 반올림하고 시간별로 요약해서 보여줘요.<br>
 지도·동네 이름: © <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors, <a href="https://opendatacommons.org/licenses/odbl/">ODbL</a> 라이선스<br>
 지도 표시: <a href="https://leafletjs.com/">Leaflet</a> (BSD-2)</span></div>
</div>

<!-- ===== 미리보기 전용 (실제 기기에서는 자동으로 사라져요) ===== -->
<div class="demo" id="demo">
 <b>미리보기 전용 조절판</b>
 <input type="range" id="sim" min="0" max="3300" value="450" step="10">
 <div>가짜 센서 전압(원래 값): <b id="simv">450</b> mV <span class="muted">(1500 넘으면 센서 이상 표시)</span></div>
 <label><input type="checkbox" id="auto" checked> 값이 조금씩 흔들리게</label>
 <label><input type="checkbox" id="lost"> XIAO 연결 끊김 상태</label>
 <label><input type="checkbox" id="tov"> 기온 직접 정하기 (옷차림 테스트)</label>
 <input type="range" id="tsim" min="-10" max="35" value="20">
 <div>테스트 기온: <b id="tsimv">20</b>℃</div>
 <label><input type="checkbox" id="hov"> 해 높이 직접 정하기 (보정 테스트)</label>
 <input type="range" id="esim" min="0" max="80" value="30">
 <div>테스트 해 높이: <b id="esimv">30</b>°</div>
 <label><input type="checkbox" id="fast"> 선크림 타이머를 10초로</label>
</div>

<script>
// 파일로 열면 미리보기(가짜 값), XIAO에서 열면 실제 값
// (GitHub Pages에 올린 공개 견본도 미리보기로 동작)
const DEMO = !/^https?:$/.test(location.protocol) || /github\.io$/.test(location.hostname);
// 아이폰 사파리는 https에서만 GPS를 줘서, GitHub에 올린 위치 페이지에 다녀와요
const GPS_PAGE = 'https://ki543219.github.io/uv-meter/loc/';
const $ = id => document.getElementById(id);
const S = (() => { try { localStorage.setItem('_t','1'); return localStorage; }
 catch (e) { const m = {}; return {getItem: k => k in m ? m[k] : null, setItem: (k,v) => { m[k] = String(v); }, removeItem: k => { delete m[k]; }}; } })();
const getJ = (k, d) => { try { return JSON.parse(S.getItem(k)) ?? d; } catch (e) { return d; } };
const setJ = (k, v) => S.setItem(k, JSON.stringify(v));
const hm = t => new Date(t).toLocaleTimeString('ko-KR', {hour:'numeric', minute:'2-digit'});
const today = () => new Date().toLocaleDateString('sv');
const clamp = (x, a, b) => Math.min(b, Math.max(a, x));
async function getJSON(url, opt = {}, ms = 6000){ const ac = new AbortController(); const t = setTimeout(() => ac.abort(), ms);
 try { const r = await fetch(url, {...opt, signal: ac.signal}); return await r.json(); } finally { clearTimeout(t); } }

// ---------- 단계별 안내 ----------
const LV = [
 [2,'낮음','#22c55e','걱정 없이 밖에서 활동해도 좋아요.',['🕶️ 눈부시면 선글라스']],
 [5,'보통','#eab308','2~3시간 넘게 밖에 있으면 피부가 탈 수 있어요. 선크림을 챙기세요.',['🧴 선크림','🧢 모자','🕶️ 선글라스']],
 [7,'높음','#f97316','1~2시간이면 피부가 탈 수 있어요. 모자와 선크림은 꼭!',['🧴 선크림','🧢 모자','🕶️ 선글라스','🌳 그늘 이용']],
 [10,'매우 높음','#ef4444','수십 분 만에도 피부가 탈 수 있어요. 한낮엔 그늘로 피하세요.',['🧴 선크림','🧢 챙 넓은 모자','🕶️ 선글라스','👕 얇은 긴소매','☂️ 양산']],
 [99,'위험','#a855f7','몇 분 만에도 피부가 탈 수 있어요. 가능하면 실내에 머무르세요.',['🏠 실내 머무르기','🧴 선크림','🧢 모자','🕶️ 선글라스','👕 긴소매']]
];
const lvOf = uv => LV.find(x => uv <= x[0]);
const lvColor = uv => lvOf(Math.round(uv))[2];

// ---------- 센서 값 → UV ----------
// 원본: GUVA-S12SD 근사표를 이어서 계산 (가중치 없음)
const T = [50,227,318,408,503,606,696,795,881,976,1079,1170];
function rawUV(mV){
 if (mV <= 0) return 0;
 if (mV < T[0]) return mV / T[0] * 0.5;
 for (let i = 1; i < T.length; i++) if (mV < T[i]) return i - 0.5 + (mV - T[i-1]) / (T[i] - T[i-1]);
 return 11.5 + (mV - T[11]) / 91;
}
// 해 높이(°) 계산: 위치 + 시각 (천문 근사식, 오차 0.5° 이내)
function sunElev(lat, lon, ms){
 const r = Math.PI/180, d = ms/86400000 - 10957.5;            // 2000-01-01 12:00 UTC 기준 일수
 const g = (357.529 + 0.98560028*d) * r, q = 280.459 + 0.98564736*d;
 const L = (q + 1.915*Math.sin(g) + 0.020*Math.sin(2*g)) * r, e = (23.439 - 0.00000036*d) * r;
 const ra = Math.atan2(Math.cos(e)*Math.sin(L), Math.cos(L)), dec = Math.asin(Math.sin(e)*Math.sin(L));
 const gmst = (18.697374558 + 24.06570982441908*d) % 24;
 const ha = (gmst*15 + lon) * r - ra;
 return Math.asin(Math.sin(lat*r)*Math.sin(dec) + Math.cos(lat*r)*Math.cos(dec)*Math.cos(ha)) / r;
}
// 해 높이 보정 배율: 해가 45°일 때 1배, 낮을수록 줄이고 높을수록 늘림 (근사)
const REF = Math.sin(45 * Math.PI/180);
function sunGain(el){ return clamp(Math.pow(Math.max(Math.sin(Math.max(el, 3) * Math.PI/180), 0.05) / REF, 1.2), 0.3, 1.3); }

// ---------- 상태 ----------
let LOC = getJ('loc', {name: '서울', lat: 37.5665, lon: 126.978});
let MODE = S.getItem('mode') || 'adj';          // 'adj' 보정값, 'raw' 원본
let CAL = +S.getItem('cal') || 1;               // 예보와 맞추기 배율
let W = getJ('wx', null);                       // 마지막 날씨 (오프라인에서도 보여주기)
let last = null, demoZero = 0;

function elevNow(){ return DEMO && $('hov').checked ? +$('esim').value : sunElev(LOC.lat, LOC.lon, Date.now()); }
function calc(mv){
 const raw = rawUV(mv), el = elevNow(), g = sunGain(el);
 return {raw, adj: raw * g * CAL, el, g};
}

// ---------- 보정값 / 원본 전환 ----------
function setMode(m){ MODE = m; S.setItem('mode', m);
 $('mAdj').classList.toggle('on', m === 'adj'); $('mRaw').classList.toggle('on', m === 'raw');
 modeTipText(); if (last) render(last); }
function modeTipText(el){
 if (el !== undefined && el < 0) { $('modeTip').textContent = '해가 진 시간이에요. 지금 값은 형광등·램프 같은 인공 자외선일 수 있어서 원본이 더 정확해요.'; return; }
 $('modeTip').textContent = MODE === 'adj' ? '해 높이를 반영해서 실제 UV 지수에 가깝게 맞춘 값이에요.'
                                          : '센서가 잰 그대로의 값이에요. 해가 낮을 땐 실제보다 높게 나올 수 있어요.';
}
$('mAdj').onclick = () => setMode('adj'); $('mRaw').onclick = () => setMode('raw');

// ---------- 측정값 가져오기 ----------
async function getData(){
 if (!DEMO) return getJSON('/data', {}, 3000);
 if ($('lost').checked) throw new Error('lost');
 let raw = +$('sim').value; if ($('auto').checked) raw = Math.max(0, raw + (Math.random()-.5)*30);
 return {mv: Math.max(0, raw - demoZero), raw, zero: demoZero};
}

// ---------- 화면 그리기 ----------
function render(d){
 const c = calc(d.mv), bad = d.mv > 1500;
 const shown = MODE === 'adj' ? c.adj : c.raw, uv = Math.round(shown);
 const l = lvOf(uv);
 if (bad) {
  document.documentElement.style.setProperty('--c', '#f59e0b');
  $('uv').textContent = '!'; $('lv').textContent = '센서 확인'; $('arc').style.stroke = '#f59e0b'; $('arc').style.strokeDashoffset = 0;
  $('warn').style.display = 'block';
  $('warn').innerHTML = '⚠️ 센서 값이 비정상적으로 높아요 (' + Math.round(d.mv) + 'mV).<br>노랑 선(D10)이 주황 선(3V3)에 닿았거나 선이 헐거운지 확인해 주세요.';
  $('tip').textContent = ''; $('chips').innerHTML = '';
 } else {
  $('warn').style.display = 'none';
  document.documentElement.style.setProperty('--c', l[2]);
  $('arc').style.stroke = l[2]; $('arc').style.strokeDashoffset = 377 * (1 - Math.min(shown, 11) / 11);
  $('uv').textContent = uv; $('lv').textContent = l[1]; $('tip').textContent = l[3];
  $('chips').innerHTML = l[4].map(x => `<span class="chip">${x}</span>`).join('');
 }
 $('uvl').textContent = MODE === 'adj' ? 'UV 지수 (보정)' : 'UV 지수 (원본)';
 modeTipText(c.el);
 const other = MODE === 'adj' ? `원본 ${Math.round(c.raw)}` : `보정 ${Math.round(c.adj)}`;
 $('cmp').textContent = (W ? `예보 ${Math.round(W.uv)} · ` : '') + other;
 $('mv').textContent = Math.round(d.mv) + ' mV';
 // 센서 설정 카드
 $('elev').textContent = c.el > 0 ? c.el.toFixed(0) + '°' : '해 짐';
 $('gain').textContent = (c.g * CAL).toFixed(2) + '배';
 $('gainsub').textContent = CAL !== 1 ? `해 높이 ${c.g.toFixed(2)} × 맞추기 ${CAL.toFixed(2)}` : '해가 45°일 때 1배';
 $('zeromsg').textContent = `현재 영점: ${Math.round(d.zero || 0)} mV`;
 const canCal = W && W.uvClear > 0.5 && c.el >= 20 && !bad && c.raw > 0.3;
 $('calbtn').disabled = !canCal;
 $('calmsg').textContent = CAL !== 1 ? `맞춘 배율 ${CAL.toFixed(2)}배 적용 중` :
   (canCal ? '지금 맞출 수 있어요. 맑은지 확인하고 눌러 주세요.' : '해가 20° 이상이고 날씨 정보가 있을 때 맞출 수 있어요.');
 return {c, bad};
}

// ---------- 오늘 기록 (보정값 기준, 폰에 저장) ----------
function record(uv){
 let d = getJ('uvday', null); if (!d || d.date !== today()) d = {date: today(), max: -1, maxAt: 0, dose: 0, last: 0};
 const now = Date.now(), dt = d.last ? Math.min((now - d.last)/1000, 5) : 0;
 if (uv !== null) { d.dose += uv * 0.025 * dt; const r = Math.round(uv); if (r > d.max) { d.max = r; d.maxAt = now; } }
 d.last = now; setJ('uvday', d);
 $('mx').textContent = d.max < 0 ? '-' : d.max;
 $('mxt').textContent = d.max < 0 ? '아직 기록 없음' : hm(d.maxAt) + ' 기록';
 const sed = d.dose / 100;
 $('dose').textContent = sed.toFixed(1);
 $('doseb').style.width = Math.min(sed/4, 1)*100 + '%';
 $('dosetip').textContent = sed >= 2 ? '피부가 붉어질 수 있는 양에 가까워졌어요. 그늘에서 쉬어 가세요.' : '보통 피부는 약 2~3 SED부터 붉어질 수 있어요.';
}
$('reset').onclick = () => { S.removeItem('uvday'); record(null); };

// ---------- 선크림 타이머 ----------
const sunDur = () => DEMO && $('fast').checked ? 10e3 : 2*3600e3;
$('sunbtn').onclick = () => { S.setItem('sunAt', Date.now()); sunTick(); };
function sunTick(){
 const at = +S.getItem('sunAt') || 0;
 if (!at) { $('suns').textContent = '아직 안 발랐어요'; $('sunb').style.width = '0'; return; }
 const left = at + sunDur() - Date.now();
 if (left <= 0) { $('suns').innerHTML = '<span class="due">다시 바를 시간이에요!</span>'; $('sunb').style.width = '100%'; return; }
 const s = Math.ceil(left/1000), h = Math.floor(s/3600), m = Math.floor(s%3600/60), sec = s%60;
 $('suns').textContent = (h ? h+'시간 ' : '') + (h||m ? m+'분 ' : '') + (h ? '' : sec+'초 ') + '남음';
 $('sunb').style.width = (1 - left/sunDur())*100 + '%';
}

// ---------- 날씨 (폰이 핫스팟 인터넷으로 직접 가져와요) ----------
const WX = c => c===0?['☀️','맑음']:c<=2?['🌤️','구름 조금']:c===3?['☁️','흐림']:c<=48?['🌫️','안개']:c<=57?['🌦️','이슬비']:
 c<=67?['🌧️','비']:c<=77?['🌨️','눈']:c<=82?['🌧️','소나기']:c<=86?['🌨️','눈 소나기']:['⛈️','뇌우'];
function sampleW(){ const hours = [...Array(24).keys()];
 return {temp: 18, feel: 17, code: 1, pop: 10, uv: 4.2, uvClear: 4.6, uvMax: 5.8, tmax: 21, tmin: 11,
  sunrise: '07:38', sunset: '17:16', hours, uvs: hours.map(h => +(5.8*Math.exp(-((h-12.5)**2)/7)).toFixed(1)),
  name: LOC.name, at: Date.now(), sample: true}; }
async function loadWeather(){
 const url = `https://api.open-meteo.com/v1/forecast?latitude=${LOC.lat}&longitude=${LOC.lon}`
  + `&current=temperature_2m,apparent_temperature,weather_code`
  + `&hourly=uv_index,uv_index_clear_sky,precipitation_probability`
  + `&daily=temperature_2m_max,temperature_2m_min,uv_index_max,sunrise,sunset&timezone=auto&forecast_days=1`;
 try {
  const j = await getJSON(url);
  const ct = j.current.time.slice(0, 13); let i = j.hourly.time.findIndex(t => t.startsWith(ct)); if (i < 0) i = new Date().getHours();
  W = {temp: j.current.temperature_2m, feel: j.current.apparent_temperature, code: j.current.weather_code,
   pop: j.hourly.precipitation_probability[i], uv: j.hourly.uv_index[i], uvClear: j.hourly.uv_index_clear_sky[i],
   uvMax: j.daily.uv_index_max[0], tmax: j.daily.temperature_2m_max[0], tmin: j.daily.temperature_2m_min[0],
   sunrise: j.daily.sunrise[0].slice(11,16), sunset: j.daily.sunset[0].slice(11,16),
   hours: j.hourly.time.map(t => +t.slice(11,13)), uvs: j.hourly.uv_index, name: LOC.name, at: Date.now()};
  setJ('wx', W);
 } catch (e) {
  if (DEMO && (!W || W.sample)) W = sampleW();
  else if (W) W.stale = true;
 }
 drawWeather();
}
const ago = t => { const m = Math.round((Date.now() - t)/60000); return m < 1 ? '방금' : m < 60 ? m + '분 전' : Math.round(m/60) + '시간 전'; };
function drawWeather(){
 if (!W) {
  $('wic').textContent = '🌐'; $('wt').textContent = '-'; $('wd').textContent = '날씨 정보 없음'; $('wpop2').textContent = '핫스팟 인터넷이 필요해요';
  ['wmm','wpop','wuv','wuvm'].forEach(k => $(k).textContent = '-');
  $('wsrc').textContent = '인터넷에 연결되면 날씨를 가져와요.'; $('strong').textContent = '날씨 정보가 있으면 보여드려요.';
  outfit(); return;
 }
 const [ic, ds] = WX(W.code);
 $('wic').textContent = ic; $('wt').textContent = Math.round(W.temp) + '℃';
 $('wd').textContent = `${W.name} · ${ds}`;
 $('wpop2').textContent = `체감 ${Math.round(W.feel)}℃ · 비 ${W.pop}%`;
 $('wmm').textContent = `${Math.round(W.tmax)}° / ${Math.round(W.tmin)}°`;
 $('wpop').textContent = W.pop + '%';
 $('wuv').textContent = Math.round(W.uv); $('wuvc').textContent = `맑은 하늘이면 ${Math.round(W.uvClear)}`;
 $('wuvm').textContent = Math.round(W.uvMax);
 $('sunset').textContent = `일출 ${W.sunrise} · 일몰 ${W.sunset}`;
 $('wsrc').textContent = W.sample ? '미리보기라서 예시 날씨를 보여주고 있어요.'
  : `${W.name} 기준 · ${ago(W.at)} 정보` + (W.stale ? ' · 지금은 인터넷이 안 돼서 저장된 정보예요' : '');
 strongHours(); drawHours(); outfit();
}

// ---------- 시간별 UV ----------
function strongHours(){
 const span = th => { const hs = W.hours.filter((h, i) => W.uvs[i] >= th); return hs.length ? [hs[0], hs[hs.length-1] + 1] : null; };
 const hi = span(6), mid = span(3);
 $('strong').innerHTML = hi ? `자외선이 강한 시간: <b>${hi[0]}시~${hi[1]}시</b>`
  : mid ? `선크림이 필요한 시간: <b>${mid[0]}시~${mid[1]}시</b>` : '오늘은 자외선 걱정이 적은 날이에요.';
}
function drawHours(){
 const cv = $('hc'), g = cv.getContext('2d'), w = cv.width = cv.clientWidth*2, h = cv.height = 220;
 g.clearRect(0, 0, w, h);
 const from = 6, to = 19, n = to - from + 1, bw = w / n, top = Math.max(6, ...W.uvs), now = new Date().getHours();
 g.font = '20px -apple-system,system-ui,sans-serif'; g.textAlign = 'center';
 for (let k = 0; k < n; k++) {
  const hr = from + k, i = W.hours.indexOf(hr), u = i < 0 ? 0 : W.uvs[i];
  const bh = (u / top) * (h - 60), x = k*bw + bw*0.18, y = h - 30 - bh;
  g.fillStyle = lvColor(u); g.globalAlpha = hr === now ? 1 : 0.55;
  g.beginPath(); g.roundRect ? g.roundRect(x, y, bw*0.64, Math.max(bh, 3), 6) : g.rect(x, y, bw*0.64, Math.max(bh, 3)); g.fill();
  g.globalAlpha = 1;
  if (u >= 1 || hr === now) { g.fillStyle = '#e2e8f0'; g.fillText(Math.round(u), x + bw*0.32, y - 8); }
  if (k % 3 === 0 || hr === now) { g.fillStyle = hr === now ? '#e2e8f0' : '#64748b'; g.fillText(hr === now ? '지금' : hr + '시', x + bw*0.32, h - 6); }
 }
}

// ---------- 옷차림 (기온 구간은 일반적인 관례 기준) ----------
function outfit(){
 if (!W) { $('of').textContent = '날씨 정보가 있으면 추천해 드려요.'; $('ofi').innerHTML = ''; $('ofeel').textContent = ''; return; }
 const t = DEMO && $('tov').checked ? +$('tsim').value : W.feel;
 const uv = last && last.mv <= 1500 ? calc(last.mv).adj : W.uv;
 const base = t>=28?'민소매, 반팔, 반바지':t>=23?'반팔, 얇은 셔츠, 면바지':t>=20?'얇은 가디건, 긴팔 티':
  t>=17?'얇은 니트, 맨투맨':t>=12?'자켓, 가디건, 청바지':t>=9?'트렌치코트, 야상':t>=5?'코트, 히트텍, 니트':'패딩, 목도리, 장갑';
 const extra = [];
 if (uv >= 2.5) extra.push('🧴 선크림');
 if (uv >= 5.5) extra.push('🧢 모자', '🕶️ 선글라스');
 if (uv >= 7.5) extra.push('👕 얇은 긴소매');
 if (W.pop >= 50) extra.push('☂️ 우산');
 if (t <= 4) extra.push('🧤 방한용품');
 $('ofeel').textContent = `체감 ${Math.round(t)}℃`;
 $('of').textContent = base;
 $('ofi').innerHTML = extra.map(x => `<span class="chip">${x}</span>`).join('') || '<span class="muted">추가로 챙길 건 없어요</span>';
}

// ---------- 위치: 지도에서 찍기 ----------
const CITIES = {'서울':[37.5665,126.978],'인천':[37.4563,126.7052],'수원':[37.2636,127.0286],'춘천':[37.8813,127.7298],
 '강릉':[37.7519,128.8761],'대전':[36.3504,127.3845],'청주':[36.6424,127.489],'전주':[35.8242,127.148],'광주':[35.1595,126.8526],
 '대구':[35.8714,128.6014],'포항':[36.019,129.3435],'울산':[35.5384,129.3114],'부산':[35.1796,129.0756],'창원':[35.2279,128.6811],'제주':[33.4996,126.5312]};
let map = null, mk = null, pick = null;
const showLoc = () => { $('locbtn').textContent = '📍 ' + LOC.name; $('locnote').style.display = S.getItem('loc') ? 'none' : 'block'; };
$('locnote').onclick = () => { $('locbtn').scrollIntoView({behavior: 'smooth', block: 'start'}); if ($('locpanel').style.display === 'none') $('locbtn').click(); };
function setLoc(name, lat, lon){ LOC = {name, lat, lon}; setJ('loc', LOC); showLoc(); $('locpanel').style.display = 'none'; loadWeather(); }
$('cities').innerHTML = Object.keys(CITIES).map(k => `<button data-k="${k}">${k}</button>`).join('');
$('cities').onclick = e => { const k = e.target.dataset.k; if (k) setLoc(k, ...CITIES[k]); };
function loadLeaflet(){
 if (window.L) return Promise.resolve();
 return new Promise((ok, no) => {
  const l = document.createElement('link'); l.rel = 'stylesheet'; l.href = 'https://unpkg.com/leaflet@1.9.4/dist/leaflet.css'; document.head.appendChild(l);
  const s = document.createElement('script'); s.src = 'https://unpkg.com/leaflet@1.9.4/dist/leaflet.js';
  s.onload = ok; s.onerror = no; document.head.appendChild(s); setTimeout(() => no(new Error('timeout')), 8000);
 });
}
$('locbtn').onclick = async () => {
 const p = $('locpanel');
 if (p.style.display !== 'none') { p.style.display = 'none'; return; }
 p.style.display = 'block'; $('maploading').style.display = 'block'; $('mapbox').style.display = 'none'; $('mapfail').style.display = 'none';
 try {
  await loadLeaflet();
  $('maploading').style.display = 'none'; $('mapbox').style.display = 'block';
  if (!map) {
   map = L.map('map').setView([LOC.lat, LOC.lon], 13);
   L.tileLayer('https://tile.openstreetmap.org/{z}/{x}/{y}.png', {maxZoom: 18, attribution: '© <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'}).addTo(map);
   mk = L.circleMarker([LOC.lat, LOC.lon], {radius: 9, color: '#fff', weight: 2, fillColor: '#22c55e', fillOpacity: 1}).addTo(map);
   map.on('click', e => { pick = e.latlng; mk.setLatLng(pick); $('mapok').disabled = false; $('mapmsg').textContent = '이 위치로 할까요? 아래 버튼을 눌러 주세요.'; });
  } else { map.invalidateSize(); map.setView([LOC.lat, LOC.lon], 13); mk.setLatLng([LOC.lat, LOC.lon]); }
  pick = null; $('mapok').disabled = true; $('mapmsg').textContent = '지도에서 원하는 곳을 눌러 주세요.';
 } catch (e) { $('maploading').style.display = 'none'; $('mapfail').style.display = 'block'; }
};
$('mapno').onclick = () => $('locpanel').style.display = 'none';
// 위도·경도 → 동네 이름 (OpenStreetMap Nominatim)
// 이용 규칙: 1초에 1번 이하, 결과는 저장해서 같은 곳은 다시 묻지 않기, 사용자가 누를 때만 요청
let lastGeo = 0;
async function placeName(lat, lon, fallback){
 const key = lat.toFixed(3) + ',' + lon.toFixed(3), cache = getJ('geo', {});
 if (cache[key]) return cache[key];
 const wait = lastGeo + 1100 - Date.now(); if (wait > 0) await new Promise(r => setTimeout(r, wait));
 lastGeo = Date.now();
 try {
  const j = await getJSON(`https://nominatim.openstreetmap.org/reverse?format=jsonv2&zoom=16&accept-language=ko&lat=${lat}&lon=${lon}`, {}, 5000);
  const a = j.address || {};
  const parts = [a.borough || a.city_district || a.county || a.city || a.town, a.quarter || a.suburb || a.neighbourhood || a.village || a.hamlet];
  const nm = [...new Set(parts.filter(Boolean))].join(' ');
  if (!nm) return fallback;
  const keys = Object.keys(cache); if (keys.length > 50) delete cache[keys[0]];   // 최근 50곳만 기억
  cache[key] = nm; setJ('geo', cache);
  return nm;
 } catch (e) { return fallback; }
}
$('mapok').onclick = async () => {
 if (!pick) return;
 $('mapok').disabled = true; $('mapmsg').textContent = '동네 이름 찾는 중…';
 const lat = +pick.lat.toFixed(4), lon = +pick.lng.toFixed(4);
 setLoc(await placeName(lat, lon, '선택한 위치'), lat, lon);
};
// GPS: 위치 페이지로 갔다가 "#loc=위도,경도"를 들고 돌아와요
$('gpsbtn').onclick = () => location.href = GPS_PAGE + '?back=' + encodeURIComponent(location.origin);
async function takeGpsFromHash(){
 const m = location.hash.match(/^#loc=(-?\d+(?:\.\d+)?),(-?\d+(?:\.\d+)?)$/);
 if (!m) return;
 try { history.replaceState(null, '', location.pathname + location.search); } catch (e) {}   // 주소창에서 위치 지우기
 const lat = +m[1], lon = +m[2];
 if (Math.abs(lat) > 90 || Math.abs(lon) > 180) return;
 $('locbtn').textContent = '📍 동네 이름 찾는 중…';
 setLoc(await placeName(lat, lon, '내 위치'), lat, lon);
}

// ---------- 예보와 맞추기 / 영점 ----------
$('calbtn').onclick = () => {
 if (!last || !W) return;
 const c = calc(last.mv), base = c.raw * c.g;
 if (base <= 0.3) return;
 CAL = clamp(W.uvClear / base, 0.5, 2); S.setItem('cal', CAL); render(last);
};
$('calreset').onclick = () => { CAL = 1; S.removeItem('cal'); if (last) render(last); };
async function zero(reset){
 $('zeromsg').textContent = '처리 중…';
 if (DEMO) { demoZero = reset ? 0 : +$('sim').value; return; }
 try {
  const r = await getJSON('/zero' + (reset ? '?reset=1' : ''), {method: 'POST'}, 5000);
  $('zeromsg').textContent = r.msg || '완료했어요.';
 } catch (e) { $('zeromsg').textContent = '기기와 연결되지 않았어요.'; }
}
$('zerobtn').onclick = () => zero(false); $('zeroreset').onclick = () => zero(true);

// ---------- 최근 1분 그래프 ----------
const H = [];
function draw(col){ const cv = $('cv'), g = cv.getContext('2d'), w = cv.width = cv.clientWidth*2, h = cv.height = 160; g.clearRect(0,0,w,h);
 if (H.length < 2) return; g.beginPath();
 H.forEach((v,i) => { const x = i/59*w, y = h-5-(Math.min(v,11)/11)*(h-10); i ? g.lineTo(x,y) : g.moveTo(x,y); });
 g.strokeStyle = col; g.lineWidth = 4; g.lineJoin = 'round'; g.stroke(); }

// ---------- 1초마다 ----------
async function tick(){
 $('clock').textContent = hm(Date.now()); sunTick();
 try {
  const d = await getData(); last = d;
  const {c, bad} = render(d);
  const v = MODE === 'adj' ? c.adj : c.raw;
  if (!bad) { H.push(v); if (H.length > 60) H.shift(); }
  draw(bad ? '#f59e0b' : lvColor(v));
  record(bad ? null : c.adj); outfit();
  $('st').className = 'dot'; $('stt').textContent = '측정 중';
 } catch (e) {
  $('st').className = 'dot off'; $('stt').textContent = '기기 연결 끊김'; $('lv').textContent = '연결 끊김';
 }
}

if (DEMO) {
 $('sim').oninput = () => $('simv').textContent = $('sim').value;
 $('tsim').oninput = () => { $('tsimv').textContent = $('tsim').value; outfit(); };
 $('esim').oninput = () => $('esimv').textContent = $('esim').value;
 $('tov').onchange = outfit;
} else { $('demo').remove(); }

// ---------- 문장이 끝나면(. ! ?) 다음 줄로 ----------
// 화면의 모든 글자를 살펴서 "문장. 다음문장" 사이에 줄바꿈을 넣어요. 나중에 바뀌는 글자도 자동으로 처리해요.
const SENT = /([.!?])\s+(?=\S)/;
function breakSentences(root){
 const w = document.createTreeWalker(root, NodeFilter.SHOW_TEXT, {acceptNode: n =>
  n.parentElement && !n.parentElement.closest('script,style,#demo,.leaflet-container') && SENT.test(n.nodeValue)
   ? NodeFilter.FILTER_ACCEPT : NodeFilter.FILTER_REJECT});
 const list = []; while (w.nextNode()) list.push(w.currentNode);
 list.forEach(n => {
  const parts = n.nodeValue.split(/(?<=[.!?])\s+(?=\S)/), f = document.createDocumentFragment();
  parts.forEach((p, i) => { if (i) f.appendChild(document.createElement('br')); f.appendChild(document.createTextNode(p)); });
  n.replaceWith(f);
 });
}
new MutationObserver(ms => ms.forEach(m => breakSentences(m.type === 'characterData' ? m.target.parentNode : m.target)))
 .observe(document.body, {childList: true, subtree: true, characterData: true});

showLoc(); setMode(MODE); drawWeather(); breakSentences(document.body); takeGpsFromHash();
loadWeather(); setInterval(loadWeather, 10*60e3);
tick(); setInterval(tick, 1000);
</script></body></html>

)rawliteral";
