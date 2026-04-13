import { NavLink, useLocation, useNavigate } from 'react-router-dom';
import { useAuth } from '../context/AuthContext';

const navItems = [
  { label: 'Dashboard', path: '/dashboard' },
  { label: 'Students', path: '/students' },
  { label: 'Rooms', path: '/rooms' },
  { label: 'Fees', path: '/fees' },
];

const titles = {
  '/dashboard': 'Hostel dashboard',
  '/students': 'Student management',
  '/rooms': 'Room management',
  '/fees': 'Fees management',
};

export default function AppShell({ children }) {
  const { admin, logout } = useAuth();
  const location = useLocation();
  const navigate = useNavigate();

  function handleLogout() {
    logout();
    navigate('/login');
  }

  return (
    <div className="app-shell">
      <aside className="sidebar">
        <div>
          <div className="brand-mark">SH</div>
          <h1>Smart Hostel</h1>
          <p className="muted-text">Manage students, rooms, fees, and occupancy from one place.</p>
        </div>

        <nav className="nav-list">
          {navItems.map((item) => (
            <NavLink
              key={item.path}
              to={item.path}
              className={({ isActive }) => `nav-link ${isActive ? 'active' : ''}`}
            >
              {item.label}
            </NavLink>
          ))}
        </nav>

        <div className="admin-card">
          <span className="admin-badge">Admin</span>
          <strong>{admin?.name || 'Hostel Admin'}</strong>
          <span>{admin?.email || 'admin@hostel.com'}</span>
          <button className="secondary-button" onClick={handleLogout}>
            Logout
          </button>
        </div>
      </aside>

      <main className="page-area">
        <header className="page-header">
          <div>
            <span className="eyebrow">Smart Hostel Management System</span>
            <h2>{titles[location.pathname] || 'Control panel'}</h2>
          </div>
          <div className="page-chip">Protected admin workspace</div>
        </header>
        <section className="page-panel">{children}</section>
      </main>
    </div>
  );
}
