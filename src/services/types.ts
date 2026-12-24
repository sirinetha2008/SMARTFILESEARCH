export interface ContactRecord {
  id: string;
  type: 'contact';
  fullName: string;
  name: string;
  phoneNumber: string;
  email: string;
  organization: string;
  address: string;
  category: string;
  createdAt: string;
  updatedAt: string;
  accessCount: number;
}

export interface DocumentRecord {
  id: string;
  type: 'document';
  documentName: string;
  name: string;
  fileType: string;
  fileSize: number;
  fileSizeKb: number;
  filePath: string;
  category: string;
  tags: string[];
  createdAt: string;
  updatedAt: string;
  accessCount: number;
}

export type AnyRecord = ContactRecord | DocumentRecord;

export interface ApiResponse<T> {
  success: boolean;
  message?: string;
  data: T;
}

export interface SearchPayload {
  query?: string;
  prefix?: string;
  dataStructure: string;
  complexity: string;
  executionTimeUs: number;
  count: number;
  results: AnyRecord[];
}

export interface HistoryEntry {
  recordId: string;
  recordType: 'contact' | 'document';
  label: string;
  timestamp: string;
  action: string;
  record?: AnyRecord | null;
}

export interface FrequentEntry {
  recordId: string;
  recordType: 'contact' | 'document';
  label: string;
  accessCount: number;
  lastAccessed: string;
  record?: AnyRecord | null;
}

export interface UndoItem {
  type: 'contact' | 'document';
  id: string;
  label: string;
  deletedAt: string;
}

export interface DashboardStats {
  totalContacts: number;
  totalDocuments: number;
  totalRecords: number;
  totalSearches: number;
  totalOperations: number;
  duplicateBlocks: number;
  lastSearchMicros: number;
  lastSearchStructure: string;
  avlHeight: number;
  avlBalanced: boolean;
  avlRotations: number;
  bstHeight: number;
  bstValid: boolean;
  undoStackSize: number;
  duplicateAlertCount: number;
  duplicateAlerts: Array<{ field: string; value: string; ids: string }>;
  duplicateNameAlerts: Array<{ name: string; ids: string; reason: string }>;
  hashing: {
    totalIndexedIds: number;
    totalIndexedPhones: number;
    totalIndexedEmails: number;
    totalCollisions: number;
    idLoadFactor: number;
    phoneLoadFactor: number;
    emailLoadFactor: number;
  };
  recentlyAdded: HistoryEntry[];
  frequentlyAccessed: FrequentEntry[];
}

export interface HashTableVizData {
  name: string;
  bucketCount: number;
  entryCount: number;
  usedBuckets: number;
  collisionCount: number;
  maxChainLength: number;
  loadFactor: number;
  buckets: Array<{
    index: number;
    chainLength: number;
    hasCollision: boolean;
    chain: Array<{ key: string; value: string }>;
  }>;
}

export interface HashingVizPayload {
  algorithm: string;
  complexity: string;
  tables: HashTableVizData[];
  summary: DashboardStats['hashing'];
}

export interface TreeNodeViz {
  key: string;
  label: string;
  height?: number;
  balanceFactor?: number;
  duplicateCount: number;
  ids: string[];
  left: TreeNodeViz | null;
  right: TreeNodeViz | null;
}

export interface AvlVizPayload {
  algorithm: string;
  complexity: string;
  height: number;
  nodeCount: number;
  recordRefCount: number;
  isBalanced: boolean;
  totalRotations: number;
  recentRotations: Array<{ type: string; nodeKey: string; operation: string }>;
  root: TreeNodeViz | null;
}

export interface BstVizPayload {
  algorithm: string;
  complexity: string;
  height: number;
  nodeCount: number;
  recordRefCount: number;
  isValidBST: boolean;
  traversals: {
    inorder: string[];
    preorder: string[];
    postorder: string[];
  };
  root: TreeNodeViz | null;
}

export interface LinkedListVizPayload {
  algorithm: string;
  complexity: string;
  recentlyAccessedList: {
    name: string;
    size: number;
    maxCapacity: number;
    headId: string | null;
    tailId: string | null;
    nodes: Array<HistoryEntry & { position: number; hasPrev: boolean; hasNext: boolean; prevId: string | null; nextId: string | null }>;
  };
  recentlyAddedList: {
    name: string;
    size: number;
    maxCapacity: number;
    headId: string | null;
    tailId: string | null;
    nodes: Array<HistoryEntry & { position: number; hasPrev: boolean; hasNext: boolean; prevId: string | null; nextId: string | null }>;
  };
  frequentHeapRanking: FrequentEntry[];
  undoStack: UndoItem[];
}

export interface BenchmarkPayload {
  query: string;
  iterations: number;
  totalRecords: number;
  indexedAvgUs: number;
  linearAvgUs: number;
  indexedMatches: number;
  linearMatches: number;
  speedupFactor: number;
}

export interface CppTestResult {
  member: string;
  module: string;
  file: string;
  passed: boolean;
  output: string;
  durationMs: number;
}

export type PageRoute = 'dashboard' | 'contacts' | 'documents' | 'search' | 'activity' | 'visualizer' | 'team';
