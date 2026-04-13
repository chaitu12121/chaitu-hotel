import { createContext, useContext, useState } from 'react';

const AuthContext = createContext(null);

const TOKEN_KEY = 'smart_hostel_token';
const ADMIN_KEY = 'smart_hostel_admin';

export function AuthProvider({ children }) {
  const [token, setToken] = useState(() => localStorage.getItem(TOKEN_KEY));
  const [admin, setAdmin] = useState(() => {
    const savedAdmin = localStorage.getItem(ADMIN_KEY);
    return savedAdmin ? JSON.parse(savedAdmin) : null;
  });

  function login(authPayload) {
    localStorage.setItem(TOKEN_KEY, authPayload.token);
    localStorage.setItem(ADMIN_KEY, JSON.stringify(authPayload.admin));
    setToken(authPayload.token);
    setAdmin(authPayload.admin);
  }

  function logout() {
    localStorage.removeItem(TOKEN_KEY);
    localStorage.removeItem(ADMIN_KEY);
    setToken(null);
    setAdmin(null);
  }

  return (
    <AuthContext.Provider
      value={{
        token,
        admin,
        isAuthenticated: Boolean(token),
        login,
        logout,
      }}
    >
      {children}
    </AuthContext.Provider>
  );
}

export function useAuth() {
  const context = useContext(AuthContext);
  if (!context) {
    throw new Error('useAuth must be used inside AuthProvider');
  }
  return context;
}
