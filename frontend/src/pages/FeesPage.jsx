import { useEffect, useState } from 'react';
import { createFee, fetchFees, fetchStudents, getRequestErrorMessage } from '../services/api';

const defaultForm = {
  student_id: '',
  amount: '',
  due_date: '',
  status: 'pending',
};

export default function FeesPage() {
  const [students, setStudents] = useState([]);
  const [fees, setFees] = useState([]);
  const [form, setForm] = useState(defaultForm);
  const [message, setMessage] = useState('');
  const [error, setError] = useState('');

  useEffect(() => {
    loadData();
  }, []);

  async function loadData() {
    try {
      const [studentData, feeData] = await Promise.all([fetchStudents(), fetchFees()]);
      setStudents(studentData);
      setFees(feeData);
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to fetch fee data.'));
    }
  }

  function updateField(fieldName, value) {
    setForm((currentForm) => ({
      ...currentForm,
      [fieldName]: value,
    }));
  }

  async function handleSubmit(event) {
    event.preventDefault();
    setMessage('');
    setError('');

    try {
      await createFee({
        ...form,
        amount: Number(form.amount),
      });
      setForm(defaultForm);
      setMessage('Fee added successfully.');
      await loadData();
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to add fee.'));
    }
  }

  return (
    <div className="page-stack">
      <section className="split-layout">
        <form className="form-card" onSubmit={handleSubmit}>
          <div className="card-head">
            <h3>Add monthly fee</h3>
            <span>Create a fee record and track its payment status.</span>
          </div>

          <div className="form-grid">
            <label>
              <span>Student</span>
              <select value={form.student_id} onChange={(event) => updateField('student_id', event.target.value)} required>
                <option value="">Select student</option>
                {students.map((student) => (
                  <option key={student.id} value={student.id}>
                    {student.name} ({student.course})
                  </option>
                ))}
              </select>
            </label>
            <label>
              <span>Amount</span>
              <input
                type="number"
                min="1"
                step="0.01"
                value={form.amount}
                onChange={(event) => updateField('amount', event.target.value)}
                required
              />
            </label>
            <label>
              <span>Due date</span>
              <input
                type="date"
                value={form.due_date}
                onChange={(event) => updateField('due_date', event.target.value)}
                required
              />
            </label>
            <label>
              <span>Status</span>
              <select value={form.status} onChange={(event) => updateField('status', event.target.value)}>
                <option value="pending">Pending</option>
                <option value="paid">Paid</option>
                <option value="overdue">Overdue</option>
              </select>
            </label>
          </div>

          {message ? <div className="notice success">{message}</div> : null}
          {error ? <div className="notice error">{error}</div> : null}

          <button className="primary-button" type="submit">
            Add fee
          </button>
        </form>

        <article className="summary-card">
          <span className="eyebrow">Payments snapshot</span>
          <h3>{fees.length} fee records</h3>
          <p className="muted-text">Use paid, pending, and overdue statuses to keep your monthly hostel billing visible.</p>
        </article>
      </section>

      <article className="table-card">
        <div className="card-head">
          <h3>Fee history</h3>
          <span>Latest fee records sorted by due date.</span>
        </div>
        <div className="table-wrapper">
          <table>
            <thead>
              <tr>
                <th>Student ID</th>
                <th>Amount</th>
                <th>Due date</th>
                <th>Status</th>
              </tr>
            </thead>
            <tbody>
              {fees.length ? (
                fees.map((fee) => (
                  <tr key={fee.id}>
                    <td>{fee.student_id}</td>
                    <td>₹{Number(fee.amount).toLocaleString()}</td>
                    <td>{fee.due_date}</td>
                    <td>
                      <span className={`status-pill ${fee.status}`}>{fee.status}</span>
                    </td>
                  </tr>
                ))
              ) : (
                <tr>
                  <td colSpan="4" className="empty-state">
                    No fee entries available.
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      </article>
    </div>
  );
}
