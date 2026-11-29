// ============================================================
// CineBook - giao dien web (JavaScript thuan, khong dung thu vien)
// Moi du lieu deu lay tu server C++ qua cac API /api/...
// ============================================================

const state = {
  token: loadToken(),
  user: null,
  movies: [],
  movie: null,
  showtime: null,
  seats: [],
  selected: new Set(),
  payments: [],
  afterLogin: null,
  editingMovieId: null,
  genre: '',       // the loai dang loc (rong = tat ca)
  shows: [],
  mood: '',        // tam trang dang chon
  moods: [],
  strategies: [],
  suggested: [],   // ghe vua duoc goi y (de lam hieu ung)
  marathon: null,  // ket qua tim lich cay phim
};

const $ = (sel) => document.querySelector(sel);
const SEAT_NAMES = { Thuong: 'Thường', VIP: 'VIP', Doi: 'Ghế đôi' };
const MAX_SEATS = 8;

// ---------------- Tien ich ----------------
function loadToken() {
  try { return localStorage.getItem('token') || ''; } catch { return ''; }
}
function setToken(t) {
  state.token = t;
  try { t ? localStorage.setItem('token', t) : localStorage.removeItem('token'); } catch { }
}
function esc(s) {
  return String(s ?? '').replace(/[&<>"']/g, (c) =>
    ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
}
const money = (v) => Math.round(v).toLocaleString('vi-VN') + ' đ';
function parseDT(s) {   // "2026-12-05 19:30" -> Date
  const [d, t] = s.split(' ');
  const [y, m, day] = d.split('-').map(Number);
  const [h, mi] = t.split(':').map(Number);
  return new Date(y, m - 1, day, h, mi);
}
const fmtTime = (s) => s.split(' ')[1];
const fmtDay = (s) => parseDT(s).toLocaleDateString('vi-VN', { weekday: 'long', day: '2-digit', month: '2-digit' });
const fmtFull = (s) => s ? `${fmtTime(s)} · ${parseDT(s).toLocaleDateString('vi-VN')}` : '';
function posterStyle(title) {
  let h = 0;
  for (const c of title) h = (h * 31 + c.codePointAt(0)) % 360;
  return `background: linear-gradient(160deg, hsl(${h},60%,38%), hsl(${(h + 70) % 360},55%,14%))`;
}

// Poster: link https://... dung truc tiep, con ten file thi lay trong web/posters
function posterUrl(p) {
  if (!p) return '';
  return /^https?:\/\//.test(p) ? p : '/posters/' + encodeURIComponent(p);
}
// Luon ve nen mau + ten phim; neu co anh thi anh phu len tren (anh loi thi tu an)
function posterHtml(m, cls = 'poster') {
  const url = posterUrl(m.poster);
  return `<div class="${cls}" style="${posterStyle(m.title)}">
      <span>${esc(m.title)}</span>
      ${url ? `<img src="${esc(url)}" alt="${esc(m.title)}" onerror="this.remove()">` : ''}
    </div>`;
}

// Hien gia sau khi ap luat (gach gia goc neu co thay doi) + ten cac luat
function priceHtml(s) {
  const changed = s.finalPrice !== s.basePrice;
  return `${changed ? `<s class="muted">${money(s.basePrice)}</s> ` : ''}<b>${money(s.finalPrice)}</b>`;
}
function rulesHtml(rules) {
  return (rules || []).map((r) => `<span class="rule-tag ${r.includes('+') ? 'up' : 'down'}">${esc(r)}</span>`).join('');
}

function toast(msg, isError = false) {
  const el = $('#toast');
  el.textContent = msg;
  el.className = 'toast' + (isError ? ' error' : '');
  clearTimeout(toast.timer);
  toast.timer = setTimeout(() => el.classList.add('hidden'), 3500);
}
function openModal(html) {
  $('#modal-box').innerHTML = html;
  $('#modal').classList.remove('hidden');
}
function closeModal() { $('#modal').classList.add('hidden'); }

// Goi API cua server C++
async function api(path, options = {}) {
  const opts = { method: options.method || 'GET', headers: {} };
  if (state.token) opts.headers['Authorization'] = 'Bearer ' + state.token;
  if (options.body !== undefined) {
    opts.headers['Content-Type'] = 'application/json';
    opts.body = JSON.stringify(options.body);
  }
  const res = await fetch(path, opts);
  let data = null;
  try { data = await res.json(); } catch { }
  if (!res.ok) {
    if (res.status === 401) { setToken(''); state.user = null; renderUser(); }
    const err = new Error((data && data.error) || 'Có lỗi xảy ra, vui lòng thử lại');
    err.status = res.status;
    throw err;
  }
  return data;
}

// ---------------- Dieu huong ----------------
function show(name) {
  document.querySelectorAll('.view').forEach((v) => v.classList.add('hidden'));
  $('#view-' + name).classList.remove('hidden');
  document.querySelectorAll('.nav button').forEach((b) =>
    b.classList.toggle('active', b.dataset.nav === name));
  window.scrollTo(0, 0);
}

async function go(name) {
  closeModal();
  try {
    if (name === 'movies') return await loadMovies();
    if (name === 'mybookings') return await loadMyBookings();
    if (name === 'marathon') return await loadMarathon();
    if (name === 'admin') return await loadAdmin('stats');
    if (name === 'login') return show('login');
  } catch (e) { toast(e.message, true); }
}

function requireLogin(next) {
  if (state.user) return true;
  state.afterLogin = next;
  toast('Vui lòng đăng nhập để tiếp tục');
  show('login');
  return false;
}

// ---------------- Tai khoan ----------------
function renderUser() {
  const area = $('#user-area');
  const u = state.user;
  if (u) {
    const rank = u.role === 'ADMIN'
      ? '<span class="badge">Quản trị</span>'
      : `<span class="badge gold">${esc(u.rank)} · ${u.points} điểm</span>`;
    area.innerHTML = `<span>👤 ${esc(u.fullName)}</span>${rank}
      <button class="link" id="btn-logout">Đăng xuất</button>`;
  } else {
    area.innerHTML = '<button class="primary" data-nav="login">Đăng nhập</button>';
  }
  $('#nav-admin').classList.toggle('hidden', !(u && u.role === 'ADMIN'));
}

async function refreshUser() {
  if (!state.token) { state.user = null; renderUser(); return; }
  try { state.user = await api('/api/me'); } catch { state.user = null; }
  renderUser();
}

async function onLoggedIn(res) {
  setToken(res.token);
  state.user = res.user;
  renderUser();
  toast('Xin chào, ' + res.user.fullName + '!');
  const next = state.afterLogin;
  state.afterLogin = null;
  if (next) return next();
  return go(res.user.role === 'ADMIN' ? 'admin' : 'movies');
}

async function logout() {
  try { await api('/api/logout', { method: 'POST' }); } catch { }
  setToken('');
  state.user = null;
  renderUser();
  toast('Đã đăng xuất');
  go('movies');
}

// ---------------- Danh sach phim ----------------
// Bo dau tieng Viet de tim kiem: "Lật Mặt" -> "lat mat"
function normalize(s) {
  return s.normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/đ/g, 'd').replace(/Đ/g, 'D').toLowerCase();
}

async function loadMovies() {
  show('movies');
  $('#movie-grid').innerHTML = '<p class="muted">Đang tải...</p>';
  const params = new URLSearchParams();
  if (state.genre) params.set('genre', state.genre);
  if (state.mood) params.set('mood', state.mood);
  if (!state.moods.length) state.moods = await api('/api/moods');
  const [movies, shows, genres] = await Promise.all([
    api('/api/movies?' + params), api('/api/showtimes'), api('/api/genres')]);
  $('#mood-chips').innerHTML = state.moods.map((m) => `
    <button class="genre-chip mood ${m.code === state.mood ? 'active' : ''}" data-mood="${esc(m.code)}">
      ${m.note} ${esc(m.name)}</button>`).join('');
  state.movies = movies;
  state.shows = shows;
  $('#genre-chips').innerHTML = ['', ...genres].map((g) => `
    <button class="genre-chip ${g === state.genre ? 'active' : ''}" data-genre="${esc(g)}">
      ${g ? esc(g) : 'Tất cả'}</button>`).join('');
  renderMovieGrid();
}

function renderMovieGrid() {
  const grid = $('#movie-grid');
  const kw = normalize($('#movie-search').value.trim());
  const movies = state.movies.filter((m) => !kw || normalize(m.title).includes(kw));
  if (!movies.length) {
    grid.innerHTML = '<div class="empty">Không có phim phù hợp</div>';
    return;
  }
  grid.innerHTML = movies.map((m) => {
    const count = state.shows.filter((s) => s.movieId === m.id).length;
    return `
      <div class="movie-card">
        ${posterHtml(m)}
        <div class="movie-body">
          <h3>${esc(m.title)}</h3>
          <div class="card-genres">${m.genre.split(',').map((g) => g.trim()).filter(Boolean)
            .map((g) => `<span class="genre-tag" data-genre="${esc(g)}">${esc(g)}</span>`).join('')}</div>
          <div class="muted small">${m.duration} phút</div>
          <div class="small">${count ? count + ' suất sắp chiếu' : 'Chưa có suất chiếu'}</div>
          <button class="primary" data-movie="${esc(m.id)}" ${count ? '' : 'disabled'}>Đặt vé</button>
        </div>
      </div>`;
  }).join('');
}

// ---------------- Suat chieu ----------------
async function loadShowtimes(movieId) {
  if (!state.movies.length) state.movies = await api('/api/movies');
  const m = state.movies.find((x) => x.id === movieId);
  if (!m) return toast('Không tìm thấy phim', true);
  state.movie = m;
  show('showtimes');
  $('#movie-detail').innerHTML = `
    <div class="movie-detail">
      ${posterHtml(m, 'poster small')}
      <div>
        <h1>${esc(m.title)}</h1>
        <p class="muted">${esc(m.genre)} · ${m.duration} phút</p>
        <p>${esc(m.description) || '<span class="muted">Chưa có mô tả</span>'}</p>
      </div>
    </div>`;

  const list = await api('/api/showtimes?movieId=' + encodeURIComponent(movieId));
  const box = $('#showtime-list');
  if (!list.length) { box.innerHTML = '<div class="empty">Phim chưa có suất chiếu sắp tới</div>'; return; }
  const byDay = {};
  list.forEach((s) => (byDay[s.start.split(' ')[0]] ||= []).push(s));
  box.innerHTML = Object.entries(byDay).map(([day, items]) => `
    <div class="day-group">
      <h3>${fmtDay(items[0].start)}</h3>
      <div class="time-list">
        ${items.map((s) => `
          <button class="time-btn" data-showtime="${esc(s.id)}" ${s.available ? '' : 'disabled'}>
            <b>${fmtTime(s.start)}</b>
            <span>${esc(s.roomName)} · còn ${s.available}/${s.total} ghế</span><br>
            <span>Từ ${priceHtml(s)}</span>
            <div>${rulesHtml(s.rules)}</div>
          </button>`).join('')}
      </div>
    </div>`).join('');
}

// ---------------- So do ghe ----------------
async function loadSeats(showtimeId) {
  if (!state.payments.length) state.payments = await api('/api/payments');
  const data = await api('/api/showtimes/' + encodeURIComponent(showtimeId));
  state.showtime = data.showtime;
  state.seats = data.seats;
  state.selected = new Set();
  state.suggested = [];
  show('seats');

  const s = state.showtime;
  $('#seat-header').innerHTML = `
    <h1>${esc(s.movieTitle)}</h1>
    <p class="muted">${esc(s.roomName)} · ${fmtDay(s.start)} · ${fmtTime(s.start)} - ${fmtTime(s.end)}
      · Giá vé thường ${priceHtml(s)}</p>
    <div>${rulesHtml(s.rules)}</div>`;

  if (!state.strategies.length) state.strategies = await api('/api/strategies');
  $('#rec-strategy').innerHTML = state.strategies.map((x) =>
    `<option value="${esc(x.code)}" data-note="${esc(x.note)}">${esc(x.name)}</option>`).join('');
  $('#rec-count').innerHTML = [1, 2, 3, 4, 5, 6, 7, 8].map((n) =>
    `<option value="${n}" ${n === 2 ? 'selected' : ''}>${n} người</option>`).join('');
  $('#rec-note').textContent = state.strategies[0]?.note || '';

  $('#payment-list').innerHTML = state.payments.map((p, i) => `
    <label class="pay-option">
      <input type="radio" name="payment" value="${esc(p.code)}" ${i === 0 ? 'checked' : ''}
             style="width:auto;margin:3px 0 0">
      <span>${esc(p.name)}<small>${esc(p.note)}</small></span>
    </label>`).join('');

  renderSeatMap();
  renderSummary();
}

function renderSeatMap() {
  const rows = {};
  state.seats.forEach((s) => (rows[s.row] ||= []).push(s));
  $('#seat-map').innerHTML = Object.keys(rows).sort((a, b) => a - b).map((r) => {
    const seats = rows[r].sort((a, b) => a.col - b.col);
    const label = seats[0].code.replace(/\d+/g, '');
    const buttons = seats.map((s) => {
      const cls = ['seat', s.type, s.booked ? 'booked' : '', state.selected.has(s.code) ? 'selected' : '',
        state.suggested.includes(s.code) ? 'suggested' : ''].join(' ');
      return `<button class="${cls}" data-seat="${esc(s.code)}" ${s.booked ? 'disabled' : ''}
                title="${esc(s.code)} · ${SEAT_NAMES[s.type] || s.type} · ${money(s.price)}">${esc(s.code)}</button>`;
    }).join('');
    return `<div class="seat-row"><span class="row-label">${label}</span>${buttons}<span class="row-label">${label}</span></div>`;
  }).join('');
}

function renderSummary() {
  const chosen = state.seats.filter((s) => state.selected.has(s.code));
  $('#summary-seats').innerHTML = chosen.length
    ? chosen.map((s) => `<span class="chip">${esc(s.code)} · ${SEAT_NAMES[s.type]} · ${money(s.price)}</span>`).join('')
    : '<span class="muted">Chưa chọn ghế</span>';
  $('#summary-subtotal').textContent = money(chosen.reduce((sum, s) => sum + s.price, 0));
  $('#btn-book').disabled = chosen.length === 0;
}

// Goi C++ tim cum ghe lien nhau tot nhat theo tieu chi da chon
async function recommendSeats() {
  const count = $('#rec-count').value;
  const strategy = $('#rec-strategy').value;
  const codes = await api(`/api/showtimes/${encodeURIComponent(state.showtime.id)}/recommend?count=${count}&strategy=${strategy}`);
  if (!codes.length) return toast('Không còn cụm ghế liền nhau phù hợp, bạn thử giảm số người nhé', true);
  state.selected = new Set(codes);
  state.suggested = codes;
  renderSeatMap();
  renderSummary();
  toast('Đã chọn giúp bạn: ' + codes.join(', '));
}

function toggleSeat(code) {
  state.suggested = [];
  if (state.selected.has(code)) state.selected.delete(code);
  else if (state.selected.size >= MAX_SEATS) return toast(`Mỗi lần chỉ được chọn tối đa ${MAX_SEATS} ghế`, true);
  else state.selected.add(code);
  renderSeatMap();
  renderSummary();
}

async function book() {
  const showtimeId = state.showtime.id;
  if (!requireLogin(() => loadSeats(showtimeId))) return;
  if (state.user.role === 'ADMIN') return toast('Tài khoản quản trị không thể đặt vé', true);
  const payment = document.querySelector('input[name=payment]:checked')?.value;
  $('#btn-book').disabled = true;
  try {
    const b = await api('/api/bookings', {
      method: 'POST',
      body: { showtimeId, seats: [...state.selected], payment },
    });
    openModal(`
      <h2>🎉 Đặt vé thành công!</h2>
      <p><b>${esc(b.movieTitle)}</b><br>
         <span class="muted">${esc(b.roomName)} · ${fmtFull(b.start)}</span></p>
      <p>${b.tickets.map((t) => `<span class="chip">${esc(t.seat)} · ${SEAT_NAMES[t.type]}</span>`).join('')}</p>
      <div class="summary-row"><span>Tạm tính</span><span>${money(b.subtotal)}</span></div>
      <div class="summary-row"><span>${esc(b.paymentName)}</span><b>${money(b.total)}</b></div>
      <p class="muted small">Mã đơn: ${esc(b.id)}</p>
      <button class="primary block" data-nav="mybookings">Xem vé của tôi</button>
      <p></p>
      <button class="secondary block" data-close>Đóng</button>`);
    refreshUser();
    await loadSeats(showtimeId);
  } catch (e) {
    toast(e.message, true);
    if (e.status !== 401) await loadSeats(showtimeId);   // tai lai so do ghe moi nhat
  }
}

// ---------------- Cay phim lien mach ----------------
async function loadMarathon() {
  show('marathon');
  const [movies, shows] = await Promise.all([api('/api/movies'), api('/api/showtimes')]);
  if (!state.payments.length) state.payments = await api('/api/payments');
  const dates = [...new Set(shows.map((s) => s.start.split(' ')[0]))].sort();
  $('#mar-date').innerHTML = dates.map((d) => `<option value="${d}">${fmtDay(d + ' 00:00')}</option>`).join('');
  $('#mar-people').innerHTML = [1, 2, 3, 4, 5, 6, 7, 8].map((n) =>
    `<option value="${n}" ${n === 2 ? 'selected' : ''}>${n} người</option>`).join('');
  const withShows = movies.filter((m) => shows.some((s) => s.movieId === m.id));
  $('#mar-movies').innerHTML = withShows.map((m) => `
    <label class="check-item"><input type="checkbox" name="movies" value="${esc(m.id)}">
      <span>${esc(m.title)} <small class="muted">${m.duration} phút</small></span></label>`).join('');
  $('#mar-results').innerHTML = '';
}

async function searchMarathon(form) {
  const fd = new FormData(form);
  const movies = fd.getAll('movies');
  if (movies.length < 2 || movies.length > 3) return toast('Hãy chọn 2 hoặc 3 phim', true);
  const params = new URLSearchParams({
    movies: movies.join(','), date: fd.get('date'), people: fd.get('people'), maxGap: fd.get('maxGap'),
  });
  const plans = await api('/api/marathon?' + params);
  state.marathon = { plans, people: Number(fd.get('people')) };
  const box = $('#mar-results');
  if (!plans.length) {
    box.innerHTML = '<div class="empty">Không tìm được lịch phù hợp. Thử tăng thời gian nghỉ tối đa, đổi ngày hoặc bớt một phim.</div>';
    return;
  }
  box.innerHTML = `
    <div class="panel">
      <label>Phương thức thanh toán cho cả gói<select id="mar-payment">
        ${state.payments.map((p) => `<option value="${esc(p.code)}">${esc(p.name)} – ${esc(p.note)}</option>`).join('')}
      </select></label>
    </div>
    ${plans.map((p, i) => `
      <div class="plan-card">
        <div class="plan-head">
          <h3>Lịch ${i + 1}</h3>
          <span class="muted">${fmtTime(p.shows[0].start)} – ${fmtTime(p.shows[p.shows.length - 1].end)}
            · tổng thời gian chờ ${p.totalGap} phút</span>
        </div>
        <div class="timeline">
          ${p.shows.map((s, k) => `
            <div class="tl-item">
              <b>${fmtTime(s.start)} – ${fmtTime(s.end)}</b>
              <div>${esc(s.movieTitle)}</div>
              <div class="muted small">${esc(s.roomName)} · ${priceHtml(s)} · còn ${s.available} ghế</div>
            </div>
            ${k < p.gaps.length ? `<div class="gap-chip">☕ nghỉ ${p.gaps[k]} phút</div>` : ''}`).join('')}
        </div>
        <button class="primary" data-book-plan="${i}">Đặt trọn gói cho ${state.marathon.people} người</button>
      </div>`).join('')}`;
}

// Dat ve cho tung suat trong lich: moi suat tu goi y ghe dep nhat roi dat
async function bookPlan(index) {
  if (!requireLogin(loadMarathon)) return;
  if (state.user.role === 'ADMIN') return toast('Tài khoản quản trị không thể đặt vé', true);
  const plan = state.marathon.plans[index];
  const people = state.marathon.people;
  const payment = $('#mar-payment').value;
  const done = [];
  try {
    for (const s of plan.shows) {
      const seats = await api(`/api/showtimes/${encodeURIComponent(s.id)}/recommend?count=${people}&strategy=BEST`);
      if (!seats.length) throw new Error(`Suất ${fmtTime(s.start)} (${s.movieTitle}) không còn ghế liền nhau cho ${people} người`);
      done.push(await api('/api/bookings', { method: 'POST', body: { showtimeId: s.id, seats, payment } }));
    }
  } catch (e) {
    toast(e.message, true);
  }
  if (!done.length) return;
  refreshUser();
  const total = done.reduce((sum, b) => sum + b.total, 0);
  openModal(`
    <h2>${done.length === plan.shows.length ? '🎉 Đặt trọn gói thành công!' : '⚠️ Mới đặt được một phần'}</h2>
    ${done.map((b) => `<p><b>${fmtTime(b.start)} · ${esc(b.movieTitle)}</b><br>
      <span class="muted">${esc(b.roomName)} · ghế ${b.tickets.map((t) => esc(t.seat)).join(', ')}</span></p>`).join('')}
    <div class="summary-row"><span>Tổng thanh toán</span><b>${money(total)}</b></div>
    <button class="primary block" data-nav="mybookings">Xem vé của tôi</button><p></p>
    <button class="secondary block" data-close>Đóng</button>`);
}

// ---------------- Ve cua toi ----------------
async function loadMyBookings() {
  if (!requireLogin(loadMyBookings)) return;
  show('mybookings');
  const u = state.user;
  $('#my-profile').innerHTML = `
    <div class="profile">
      <div><span class="muted small">Họ tên</span><br><b>${esc(u.fullName)}</b></div>
      <div><span class="muted small">Tài khoản</span><br><b>${esc(u.username)}</b></div>
      ${u.role === 'CUSTOMER' ? `
        <div><span class="muted small">Hạng thành viên</span><br><b>${esc(u.rank)}</b></div>
        <div><span class="muted small">Điểm tích lũy</span><br><b>${u.points}</b></div>` : ''}
    </div>`;
  const list = await api('/api/bookings/mine');
  $('#my-bookings').innerHTML = list.length ? list.map(bookingCard).join('')
    : '<div class="empty">Bạn chưa đặt vé nào. <a href="#" data-nav="movies">Đặt vé ngay</a></div>';
}

function bookingCard(b) {
  const active = b.status === 'PAID';
  const canCancel = active && b.start && parseDT(b.start) > new Date();
  return `
    <div class="booking-card">
      <div>
        <h3>${esc(b.movieTitle)}</h3>
        <div class="muted">${esc(b.roomName)} · ${fmtFull(b.start)}</div>
        <p>${b.tickets.map((t) => `<span class="chip">${esc(t.seat)} · ${SEAT_NAMES[t.type]}</span>`).join('')}</p>
        <div class="muted small">Mã đơn ${esc(b.id)} · ${esc(b.paymentName)} · đặt lúc ${fmtFull(b.createdAt)}</div>
      </div>
      <div class="right">
        <span class="badge ${active ? 'ok' : 'cancel'}">${active ? 'Đã thanh toán' : 'Đã hủy'}</span>
        <span class="price">${money(b.total)}</span>
        ${canCancel ? `<button class="danger" data-cancel="${esc(b.id)}">Hủy vé</button>` : ''}
      </div>
    </div>`;
}

async function cancelBooking(id, reload) {
  if (!confirm('Bạn chắc chắn muốn hủy đơn ' + id + '?')) return;
  try {
    await api(`/api/bookings/${encodeURIComponent(id)}/cancel`, { method: 'POST' });
    toast('Đã hủy vé');
    refreshUser();
    await reload();
  } catch (e) { toast(e.message, true); }
}

// ---------------- Quan tri ----------------
async function loadAdmin(tab) {
  if (!requireLogin(() => loadAdmin(tab))) return;
  if (state.user.role !== 'ADMIN') return toast('Chỉ quản trị viên mới vào được trang này', true);
  show('admin');
  document.querySelectorAll('[data-admin]').forEach((b) => b.classList.toggle('active', b.dataset.admin === tab));
  const box = $('#admin-content');
  box.innerHTML = '<p class="muted">Đang tải...</p>';
  if (tab === 'stats') return renderStats(box);
  if (tab === 'movies') return renderAdminMovies(box);
  if (tab === 'showtimes') return renderAdminShowtimes(box);
  if (tab === 'bookings') return renderAdminBookings(box);
}

async function renderStats(box) {
  const s = await api('/api/admin/stats');
  const max = Math.max(1, ...s.revenueByMovie.map((x) => x.revenue));
  const card = (label, value) => `<div class="stat"><span class="muted small">${label}</span><b>${value}</b></div>`;
  box.innerHTML = `
    <div class="stat-grid">
      ${card('Doanh thu', money(s.revenue))}
      ${card('Vé đã bán', s.ticketsSold)}
      ${card('Đơn hợp lệ', s.activeBookings)}
      ${card('Đơn đã hủy', s.cancelledBookings)}
      ${card('Số phim', s.movieCount)}
      ${card('Suất chiếu', s.showtimeCount)}
      ${card('Khách hàng', s.customerCount)}
    </div>
    <div class="panel">
      <h3>Doanh thu theo phim</h3>
      ${s.revenueByMovie.map((x) => `
        <div class="bar-row">
          <span>${esc(x.title)}</span>
          <div class="bar"><i style="width:${(x.revenue / max) * 100}%"></i></div>
          <b>${money(x.revenue)}</b>
        </div>`).join('') || '<p class="muted">Chưa có dữ liệu</p>'}
    </div>`;
}

async function renderAdminMovies(box) {
  const movies = await api('/api/movies');
  state.movies = movies;
  const editing = movies.find((m) => m.id === state.editingMovieId);
  box.innerHTML = `
    <div class="panel">
      <h3>${editing ? 'Sửa phim ' + esc(editing.id) : 'Thêm phim mới'}</h3>
      <form id="form-movie">
        <div class="form-grid">
          <label>Tên phim<input name="title" required value="${esc(editing?.title)}"></label>
          <label>Thể loại (nhiều thể loại cách nhau dấu phẩy)<input name="genre" placeholder="Hành động, Phiêu lưu" required value="${esc(editing?.genre)}"></label>
          <label>Thời lượng (phút)<input name="duration" type="number" min="1" max="600" required value="${editing?.duration ?? ''}"></label>
        </div>
        <label>Poster (tên file trong web/posters, VD: dune.jpg — hoặc link ảnh https://...)
          <input name="poster" value="${esc(editing?.poster)}" placeholder="dune.jpg"></label>
        <label>Mô tả<textarea name="description" rows="2">${esc(editing?.description)}</textarea></label>
        <button class="primary" type="submit">${editing ? 'Lưu thay đổi' : 'Thêm phim'}</button>
        ${editing ? '<button class="secondary" type="button" data-cancel-edit>Hủy sửa</button>' : ''}
      </form>
    </div>
    <table>
      <tr><th>Mã</th><th>Tên phim</th><th>Thể loại</th><th>Thời lượng</th><th></th></tr>
      ${movies.map((m) => `
        <tr>
          <td>${esc(m.id)}</td><td>${esc(m.title)}</td><td>${esc(m.genre)}</td><td>${m.duration} phút</td>
          <td style="text-align:right">
            <button class="secondary" data-edit-movie="${esc(m.id)}">Sửa</button>
            <button class="danger" data-del-movie="${esc(m.id)}">Xóa</button>
          </td>
        </tr>`).join('')}
    </table>`;
}

// Danh sach gio dang 24h: 08:00, 08:15, ... 23:45
function timeOptions() {
  let html = '';
  for (let m = 8 * 60; m <= 23 * 60 + 45; m += 15) {
    const t = String(Math.floor(m / 60)).padStart(2, '0') + ':' + String(m % 60).padStart(2, '0');
    html += `<option value="${t}">${t}</option>`;
  }
  return html;
}

async function renderAdminShowtimes(box) {
  const [movies, rooms, shows] = await Promise.all([
    api('/api/movies'), api('/api/admin/rooms'), api('/api/showtimes?all=1')]);
  box.innerHTML = `
    <div class="panel">
      <h3>Thêm suất chiếu</h3>
      <form id="form-showtime">
        <div class="form-grid">
          <label>Phim<select name="movieId" required>
            ${movies.map((m) => `<option value="${esc(m.id)}">${esc(m.title)} (${m.duration}')</option>`).join('')}
          </select></label>
          <label>Phòng<select name="roomId" required>
            ${rooms.map((r) => `<option value="${esc(r.id)}">${esc(r.name)} (${r.seatCount} ghế)</option>`).join('')}
          </select></label>
          <label>Ngày chiếu<input name="date" type="date" required></label>
          <label>Giờ chiếu (24h)<select name="time" required>${timeOptions()}</select></label>
          <label>Giá cơ bản (đ)<input name="price" type="number" min="1000" step="1000" value="75000" required></label>
        </div>
        <button class="primary" type="submit">Thêm suất chiếu</button>
        <span class="muted small">Hệ thống tự kiểm tra trùng lịch trong cùng phòng (tính cả 15 phút dọn phòng).</span>
      </form>
    </div>
    <table>
      <tr><th>Mã</th><th>Giờ chiếu</th><th>Phim</th><th>Phòng</th><th>Đã bán</th><th>Giá</th><th>Trạng thái</th><th></th></tr>
      ${shows.map((s) => `
        <tr>
          <td>${esc(s.id)}</td><td>${fmtFull(s.start)}</td><td>${esc(s.movieTitle)}</td><td>${esc(s.roomName)}</td>
          <td>${s.total - s.available}/${s.total}</td><td>${money(s.basePrice)}</td>
          <td>${s.upcoming ? '<span class="badge ok">Sắp chiếu</span>' : '<span class="badge">Đã chiếu</span>'}</td>
          <td><button class="danger" data-del-showtime="${esc(s.id)}">Xóa</button></td>
        </tr>`).join('')}
    </table>`;
}

async function renderAdminBookings(box) {
  const list = await api('/api/admin/bookings');
  box.innerHTML = list.length ? `
    <table>
      <tr><th>Mã</th><th>Khách hàng</th><th>Phim / suất</th><th>Ghế</th><th>Thanh toán</th><th>Tổng</th><th>Trạng thái</th><th></th></tr>
      ${list.map((b) => `
        <tr>
          <td>${esc(b.id)}</td><td>${esc(b.customerName)}</td>
          <td>${esc(b.movieTitle)}<br><span class="muted small">${fmtFull(b.start)}</span></td>
          <td>${b.tickets.map((t) => esc(t.seat)).join(', ')}</td>
          <td>${esc(b.paymentName)}</td><td>${money(b.total)}</td>
          <td><span class="badge ${b.status === 'PAID' ? 'ok' : 'cancel'}">${b.status === 'PAID' ? 'Đã thanh toán' : 'Đã hủy'}</span></td>
          <td>${b.status === 'PAID' ? `<button class="danger" data-admin-cancel="${esc(b.id)}">Hủy</button>` : ''}</td>
        </tr>`).join('')}
    </table>` : '<div class="empty">Chưa có đơn vé nào</div>';
}

// ---------------- Su kien ----------------
document.addEventListener('click', async (e) => {
  const t = e.target.closest('button, a, [data-nav], [data-genre]');
  if (e.target.id === 'modal') return closeModal();
  if (!t) return;
  const d = t.dataset;
  try {
    if (d.nav) { e.preventDefault(); return go(d.nav); }
    if ('genre' in d) { state.genre = d.genre; return loadMovies(); }
    if (d.mood) { state.mood = state.mood === d.mood ? '' : d.mood; return loadMovies(); }   // bam lan 2 de bo chon
    if (t.id === 'btn-recommend') return recommendSeats();
    if (d.bookPlan) return bookPlan(Number(d.bookPlan));
    if ('close' in d) return closeModal();
    if (t.id === 'btn-logout') return logout();
    if (d.movie) return loadShowtimes(d.movie);
    if (d.showtime) return loadSeats(d.showtime);
    if (d.seat) return toggleSeat(d.seat);
    if (t.id === 'btn-book') return book();
    if (t.id === 'back-to-showtimes') return loadShowtimes(state.showtime.movieId);
    if (d.cancel) return cancelBooking(d.cancel, loadMyBookings);
    if (d.auth) {
      document.querySelectorAll('[data-auth]').forEach((b) => b.classList.toggle('active', b === t));
      $('#form-login').classList.toggle('hidden', d.auth !== 'login');
      $('#form-register').classList.toggle('hidden', d.auth !== 'register');
      return;
    }
    if (d.admin) { state.editingMovieId = null; return loadAdmin(d.admin); }
    if (d.editMovie) { state.editingMovieId = d.editMovie; return loadAdmin('movies'); }
    if ('cancelEdit' in d) { state.editingMovieId = null; return loadAdmin('movies'); }
    if (d.delMovie) {
      if (!confirm('Xóa phim ' + d.delMovie + '?')) return;
      await api('/api/admin/movies/' + encodeURIComponent(d.delMovie), { method: 'DELETE' });
      toast('Đã xóa phim');
      return loadAdmin('movies');
    }
    if (d.delShowtime) {
      if (!confirm('Xóa suất chiếu ' + d.delShowtime + '?')) return;
      await api('/api/admin/showtimes/' + encodeURIComponent(d.delShowtime), { method: 'DELETE' });
      toast('Đã xóa suất chiếu');
      return loadAdmin('showtimes');
    }
    if (d.adminCancel) return cancelBooking(d.adminCancel, () => loadAdmin('bookings'));
  } catch (err) { toast(err.message, true); }
});

// Tim kiem ngay khi go, khong can tai lai tu server
document.addEventListener('input', (e) => {
  if (e.target.id === 'movie-search') renderMovieGrid();
});

document.addEventListener('change', (e) => {
  if (e.target.id === 'rec-strategy')
    $('#rec-note').textContent = e.target.selectedOptions[0]?.dataset.note || '';
});

document.addEventListener('submit', async (e) => {
  e.preventDefault();
  const form = e.target;
  const data = Object.fromEntries(new FormData(form));
  const btn = form.querySelector('button[type=submit]');
  btn.disabled = true;
  try {
    if (form.id === 'form-login') {
      await onLoggedIn(await api('/api/login', { method: 'POST', body: data }));
      form.reset();
    } else if (form.id === 'form-register') {
      await onLoggedIn(await api('/api/register', { method: 'POST', body: data }));
      form.reset();
    } else if (form.id === 'form-marathon') {
      await searchMarathon(form);
    } else if (form.id === 'form-movie') {
      const body = { ...data, duration: Number(data.duration) };
      if (state.editingMovieId) {
        await api('/api/admin/movies/' + encodeURIComponent(state.editingMovieId), { method: 'PUT', body });
        toast('Đã lưu thay đổi');
      } else {
        await api('/api/admin/movies', { method: 'POST', body });
        toast('Đã thêm phim');
      }
      state.editingMovieId = null;
      await loadAdmin('movies');
    } else if (form.id === 'form-showtime') {
      await api('/api/admin/showtimes', { method: 'POST', body: { ...data, start: data.date + ' ' + data.time, price: Number(data.price) } });
      toast('Đã thêm suất chiếu');
      await loadAdmin('showtimes');
    }
  } catch (err) {
    toast(err.message, true);
  } finally {
    btn.disabled = false;
  }
});

// ---------------- Khoi dong ----------------
(async function init() {
  await refreshUser();
  go('movies');
})();
