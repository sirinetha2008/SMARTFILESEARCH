import type {
  AnyRecord,
  ApiResponse,
  AvlVizPayload,
  BenchmarkPayload,
  BstVizPayload,
  ContactRecord,
  CppTestResult,
  DashboardStats,
  DocumentRecord,
  FrequentEntry,
  HashingVizPayload,
  HistoryEntry,
  LinkedListVizPayload,
  SearchPayload,
  UndoItem,
} from './types';

async function request<T>(url: string, options?: RequestInit): Promise<ApiResponse<T>> {
  const res = await fetch(url, {
    headers: { 'Content-Type': 'application/json', ...(options?.headers || {}) },
    ...options,
  });

  const json = (await res.json().catch(() => ({
    success: false,
    message: `Server returned HTTP ${res.status}`,
    data: null,
  }))) as ApiResponse<T>;

  if (!res.ok || !json.success) {
    throw new Error(json.message || `Request failed (${res.status})`);
  }
  return json;
}

export const api = {
  getStats: () => request<DashboardStats>('/api/dashboard/stats'),

  // Contacts
  listContacts: (params?: { q?: string; prefix?: string; sort?: string }) => {
    const qs = new URLSearchParams();
    if (params?.q) qs.set('q', params.q);
    if (params?.prefix) qs.set('prefix', params.prefix);
    if (params?.sort) qs.set('sort', params.sort);
    const suffix = qs.toString() ? `?${qs}` : '';
    return request<ContactRecord[]>(`/api/contacts${suffix}`);
  },
  createContact: (payload: Partial<ContactRecord>) =>
    request<ContactRecord>('/api/contacts', { method: 'POST', body: JSON.stringify(payload) }),
  updateContact: (id: string, payload: Partial<ContactRecord>) =>
    request<ContactRecord>(`/api/contacts/${encodeURIComponent(id)}`, { method: 'PUT', body: JSON.stringify(payload) }),
  deleteContact: (id: string) =>
    request<{ deletedId: string; undoStackSize: number }>(`/api/contacts/${encodeURIComponent(id)}`, { method: 'DELETE' }),

  // Documents
  listDocuments: (params?: { q?: string; prefix?: string; sort?: string }) => {
    const qs = new URLSearchParams();
    if (params?.q) qs.set('q', params.q);
    if (params?.prefix) qs.set('prefix', params.prefix);
    if (params?.sort) qs.set('sort', params.sort);
    const suffix = qs.toString() ? `?${qs}` : '';
    return request<DocumentRecord[]>(`/api/documents${suffix}`);
  },
  createDocument: (payload: Partial<DocumentRecord> & { tags?: string[] | string }) =>
    request<DocumentRecord>('/api/documents', { method: 'POST', body: JSON.stringify(payload) }),
  updateDocument: (id: string, payload: Partial<DocumentRecord> & { tags?: string[] | string }) =>
    request<DocumentRecord>(`/api/documents/${encodeURIComponent(id)}`, { method: 'PUT', body: JSON.stringify(payload) }),
  deleteDocument: (id: string) =>
    request<{ deletedId: string; undoStackSize: number }>(`/api/documents/${encodeURIComponent(id)}`, { method: 'DELETE' }),

  // Search & Records
  smartSearch: (q: string, type = 'all') =>
    request<SearchPayload>(`/api/search?q=${encodeURIComponent(q)}&type=${encodeURIComponent(type)}`),
  prefixSearch: (prefix: string, type = 'all') =>
    request<SearchPayload>(`/api/search/prefix?prefix=${encodeURIComponent(prefix)}&type=${encodeURIComponent(type)}`),
  benchmarkSearch: (q: string) =>
    request<BenchmarkPayload>(`/api/search/benchmark?q=${encodeURIComponent(q)}`),
  getRecord: (id: string, track = true) =>
    request<AnyRecord>(`/api/records/${encodeURIComponent(id)}?track=${track ? '1' : '0'}`),
  getAlphabetical: (order: 'asc' | 'desc' = 'asc') =>
    request<{ order: string; dataStructure: string; complexity: string; executionTimeUs: number; isValidBST: boolean; records: AnyRecord[] }>(
      `/api/records/alphabetical?order=${order}`
    ),

  // History
  getRecentHistory: (limit = 20) =>
    request<{ recentlyAccessed: HistoryEntry[]; recentlyAdded: HistoryEntry[]; undoStack: UndoItem[] }>(
      `/api/history/recent?limit=${limit}`
    ),
  getFrequentHistory: (limit = 10) =>
    request<{ algorithm: string; complexity: string; records: FrequentEntry[] }>(`/api/history/frequent?limit=${limit}`),
  clearHistory: () => request<Record<string, never>>('/api/history', { method: 'DELETE' }),

  // DSA Visualizations
  getHashingViz: () => request<HashingVizPayload>('/api/dsa/hashing'),
  getAvlViz: () => request<AvlVizPayload>('/api/dsa/avl'),
  getBstViz: () => request<BstVizPayload>('/api/dsa/bst'),
  getLinkedListViz: () => request<LinkedListVizPayload>('/api/dsa/linkedlist'),

  // Advanced features
  undoDelete: () => request<AnyRecord>('/api/undo', { method: 'POST' }),
  exportCsv: (target: 'contacts' | 'documents') =>
    request<{ filename: string; csv: string }>(`/api/export/csv?target=${target}`),
  importContactsCsv: (csv: string) =>
    request<{ imported: number; skipped: number }>('/api/import/csv', { method: 'POST', body: JSON.stringify({ csv }) }),

  // Real C++ unit test runner
  runCppTests: () => request<{ allPassed: boolean; results: CppTestResult[] }>('/api/project/tests'),
};

export function formatBytes(kb: number): string {
  if (!Number.isFinite(kb) || kb <= 0) return '0 KB';
  if (kb >= 1024) return `${(kb / 1024).toFixed(2)} MB`;
  return `${kb.toFixed(1)} KB`;
}

export function formatDateShort(iso: string): string {
  if (!iso) return '—';
  const d = new Date(iso);
  if (Number.isNaN(d.getTime())) return iso.slice(0, 10);
  return d.toLocaleDateString('en-US', { month: 'short', day: 'numeric', year: 'numeric' });
}

export function formatDateTime(iso: string): string {
  if (!iso) return '—';
  const d = new Date(iso);
  if (Number.isNaN(d.getTime())) return iso;
  return d.toLocaleString('en-US', {
    month: 'short',
    day: 'numeric',
    hour: '2-digit',
    minute: '2-digit',
  });
}

export function downloadTextFile(filename: string, content: string, mime = 'text/csv;charset=utf-8;') {
  const blob = new Blob([content], { type: mime });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}
