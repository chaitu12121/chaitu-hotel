import { useState } from 'react';
import { useNavigate } from 'react-router-dom';
import { useAuth } from '../context/AuthContext';
import { getRequestErrorMessage, loginRequest } from '../services/api';

export default function LoginPage() {
  const navigate = useNavigate();
  const { login } = useAuth();
  const [form, setForm] = useState({
    email: 'admin@hostel.com',
    password: 'Admin@123',
  });
  const [submitting, setSubmitting] = useState(false);
  const [error, setError] = useState('');

  async function handleSubmit(event) {
    event.preventDefault();
    setSubmitting(true);
    setError('');

    try {
      const authPayload = await loginRequest(form);
      login(authPayload);
      navigate('/dashboard');
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to login right now.'));
    } finally {
      setSubmitting(false);
    }
  }

  function updateField(fieldName, value) {
    setForm((currentForm) => ({
      ...currentForm,
      [fieldName]: value,
    }));
  }

  return (
    <div className="login-page">
      <section className="login-panel">
        <div>
          <span className="eyebrow">Full stack demo</span>
          <h1>Smart Hostel Management System</h1>
          <p className="muted-text">
            Sign in as an admin to manage student records, room occupancy, fees, and hostel analytics.
          </p>
        </div>

        <form className="form-card" onSubmit={handleSubmit}>
          <div className="form-grid single-column">
            <label>
              <span>Email</span>
              <input
                type="email"
                value={form.email}
                onChange={(event) => updateField('email', event.target.value)}
                placeholder="admin@hostel.com"
                required
              />
            </label>

            <label>
              <span>Password</span>
              <input
                type="password"
                value={form.password}
                onChange={(event) => updateField('password', event.target.value)}
                placeholder="Enter password"
                required
              />
            </label>
          </div>

          {error ? <div className="notice error">{error}</div> : null}

          <button className="primary-button" disabled={submitting} type="submit">
            {submitting ? 'Signing in...' : 'Login'}
          </button>
        </form>
      </section>
    </div>
  );
}
