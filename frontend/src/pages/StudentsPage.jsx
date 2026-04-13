import { useEffect, useState } from 'react';
import { createStudent, deleteStudent, fetchStudents, getRequestErrorMessage, updateStudent } from '../services/api';

const defaultForm = {
  name: '',
  email: '',
  phone: '',
  course: '',
  year: 1,
};

export default function StudentsPage() {
  const [students, setStudents] = useState([]);
  const [form, setForm] = useState(defaultForm);
  const [editingId, setEditingId] = useState('');
  const [submitting, setSubmitting] = useState(false);
  const [message, setMessage] = useState('');
  const [error, setError] = useState('');

  useEffect(() => {
    loadStudents();
  }, []);

  async function loadStudents() {
    try {
      const data = await fetchStudents();
      setStudents(data);
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to fetch students.'));
    }
  }

  function updateField(fieldName, value) {
    setForm((currentForm) => ({
      ...currentForm,
      [fieldName]: fieldName === 'year' ? Number(value) : value,
    }));
  }

  function resetForm() {
    setForm(defaultForm);
    setEditingId('');
  }

  async function handleSubmit(event) {
    event.preventDefault();
    setSubmitting(true);
    setError('');
    setMessage('');

    try {
      if (editingId) {
        await updateStudent(editingId, form);
        setMessage('Student updated successfully.');
      } else {
        await createStudent(form);
        setMessage('Student added successfully.');
      }
      resetForm();
      await loadStudents();
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to save student.'));
    } finally {
      setSubmitting(false);
    }
  }

  async function handleDelete(studentId) {
    if (!window.confirm('Delete this student record?')) {
      return;
    }

    try {
      await deleteStudent(studentId);
      setMessage('Student deleted successfully.');
      await loadStudents();
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to delete student.'));
    }
  }

  function handleEdit(student) {
    setEditingId(student.id);
    setForm({
      name: student.name,
      email: student.email,
      phone: student.phone,
      course: student.course,
      year: student.year,
    });
    setMessage('');
    setError('');
  }

  return (
    <div className="page-stack">
      <section className="split-layout">
        <form className="form-card" onSubmit={handleSubmit}>
          <div className="card-head">
            <h3>{editingId ? 'Update student' : 'Add student'}</h3>
            <span>Maintain hostel student records with room visibility.</span>
          </div>

          <div className="form-grid">
            <label>
              <span>Name</span>
              <input value={form.name} onChange={(event) => updateField('name', event.target.value)} required />
            </label>
            <label>
              <span>Email</span>
              <input type="email" value={form.email} onChange={(event) => updateField('email', event.target.value)} required />
            </label>
            <label>
              <span>Phone</span>
              <input value={form.phone} onChange={(event) => updateField('phone', event.target.value)} required />
            </label>
            <label>
              <span>Course</span>
              <input value={form.course} onChange={(event) => updateField('course', event.target.value)} required />
            </label>
            <label>
              <span>Year</span>
              <input
                type="number"
                min="1"
                max="8"
                value={form.year}
                onChange={(event) => updateField('year', event.target.value)}
                required
              />
            </label>
          </div>

          {message ? <div className="notice success">{message}</div> : null}
          {error ? <div className="notice error">{error}</div> : null}

          <div className="button-row">
            <button className="primary-button" disabled={submitting} type="submit">
              {submitting ? 'Saving...' : editingId ? 'Update student' : 'Add student'}
            </button>
            {editingId ? (
              <button className="secondary-button" onClick={resetForm} type="button">
                Cancel edit
              </button>
            ) : null}
          </div>
        </form>

        <article className="summary-card">
          <span className="eyebrow">Quick view</span>
          <h3>{students.length} students</h3>
          <p className="muted-text">Allocated room IDs appear in the table so room assignment stays visible while editing records.</p>
        </article>
      </section>

      <article className="table-card">
        <div className="card-head">
          <h3>All students</h3>
          <span>Update or delete records as needed.</span>
        </div>
        <div className="table-wrapper">
          <table>
            <thead>
              <tr>
                <th>Name</th>
                <th>Email</th>
                <th>Phone</th>
                <th>Course</th>
                <th>Year</th>
                <th>Room</th>
                <th>Actions</th>
              </tr>
            </thead>
            <tbody>
              {students.length ? (
                students.map((student) => (
                  <tr key={student.id}>
                    <td>{student.name}</td>
                    <td>{student.email}</td>
                    <td>{student.phone}</td>
                    <td>{student.course}</td>
                    <td>{student.year}</td>
                    <td>{student.room_id || 'Unassigned'}</td>
                    <td className="action-row">
                      <button className="link-button" onClick={() => handleEdit(student)} type="button">
                        Edit
                      </button>
                      <button className="link-button danger" onClick={() => handleDelete(student.id)} type="button">
                        Delete
                      </button>
                    </td>
                  </tr>
                ))
              ) : (
                <tr>
                  <td colSpan="7" className="empty-state">
                    No students added yet.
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
