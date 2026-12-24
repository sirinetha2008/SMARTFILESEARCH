import { useMemo, useState } from 'react';
import { Play, RotateCcw } from 'lucide-react';
import type { AvlVizPayload, BstVizPayload, TreeNodeViz } from '../services/types';

interface PositionedNode {
  node: TreeNodeViz;
  x: number;
  y: number;
  parentX?: number;
  parentY?: number;
}

function layoutTree(root: TreeNodeViz | null): { nodes: PositionedNode[]; width: number; height: number } {
  if (!root) return { nodes: [], width: 640, height: 220 };

  const nodes: PositionedNode[] = [];
  let leafIndex = 0;
  let maxDepth = 0;
  const xStep = 128;
  const yStep = 94;

  const assign = (node: TreeNodeViz, depth: number): number => {
    if (depth > maxDepth) maxDepth = depth;
    const leftX = node.left ? assign(node.left, depth + 1) : null;
    const x =
      node.left && node.right
        ? 0 // updated below
        : node.left
          ? (leftX ?? 0) + xStep * 0.45
          : node.right
            ? leafIndex * xStep
            : leafIndex++ * xStep;

    let finalX = x;
    let rightX: number | null = null;
    if (node.right) {
      if (!node.left) leafIndex++;
      rightX = assign(node.right, depth + 1);
      if (node.left && leftX !== null) {
        finalX = (leftX + rightX) / 2;
      } else {
        finalX = rightX - xStep * 0.45;
      }
    }

    nodes.push({ node, x: finalX + 80, y: depth * yStep + 56 });
    return finalX;
  };

  assign(root, 0);

  // Build parent pointers by matching keys
  const coordMap = new Map<string, { x: number; y: number }>();
  for (const pn of nodes) coordMap.set(pn.node.key, { x: pn.x, y: pn.y });
  for (const pn of nodes) {
    if (pn.node.left) {
      const child = nodes.find((n) => n.node.key === pn.node.left?.key);
      if (child) {
        child.parentX = pn.x;
        child.parentY = pn.y;
      }
    }
    if (pn.node.right) {
      const child = nodes.find((n) => n.node.key === pn.node.right?.key);
      if (child) {
        child.parentX = pn.x;
        child.parentY = pn.y;
      }
    }
  }

  let minX = Infinity;
  let maxX = -Infinity;
  for (const pn of nodes) {
    minX = Math.min(minX, pn.x);
    maxX = Math.max(maxX, pn.x);
  }
  const shift = 80 - minX;
  for (const pn of nodes) {
    pn.x += shift;
    if (pn.parentX !== undefined) pn.parentX += shift;
  }

  return {
    nodes,
    width: Math.max(760, maxX - minX + 180),
    height: Math.max(260, (maxDepth + 1) * yStep + 60),
  };
}

interface TreeVizProps {
  mode: 'avl' | 'bst';
  avlData?: AvlVizPayload | null;
  bstData?: BstVizPayload | null;
  onSelectId: (id: string) => void;
}

export function TreeViz({ mode, avlData, bstData, onSelectId }: TreeVizProps) {
  const [traversalMode, setTraversalMode] = useState<'inorder' | 'preorder' | 'postorder'>('inorder');
  const [stepIdx, setStepIdx] = useState<number>(-1);
  const [selectedNode, setSelectedNode] = useState<TreeNodeViz | null>(null);

  const root = mode === 'avl' ? avlData?.root ?? null : bstData?.root ?? null;
  const layout = useMemo(() => layoutTree(root), [root]);

  const activeSequence = mode === 'bst' && bstData ? bstData.traversals[traversalMode] : [];
  const activeLabel = stepIdx >= 0 && stepIdx < activeSequence.length ? activeSequence[stepIdx] : null;

  const runStepper = () => {
    if (activeSequence.length === 0) return;
    let i = 0;
    setStepIdx(0);
    const timer = window.setInterval(() => {
      i += 1;
      if (i >= activeSequence.length) {
        window.clearInterval(timer);
      } else {
        setStepIdx(i);
      }
    }, 420);
  };

  return (
    <div className="space-y-5">
      {/* Top stats bar */}
      <div className="grid grid-cols-2 sm:grid-cols-4 gap-4 border-y border-neutral-200 dark:border-white/10 py-4">
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Tree Height</div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {mode === 'avl' ? avlData?.height ?? 0 : bstData?.height ?? 0}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Unique Name Nodes</div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {mode === 'avl' ? avlData?.nodeCount ?? 0 : bstData?.nodeCount ?? 0}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">
            {mode === 'avl' ? 'Balance Check' : 'BST Property'}
          </div>
          <div className={`mt-1 text-sm font-semibold ${(mode === 'avl' ? avlData?.isBalanced : bstData?.isValidBST) ? 'text-[#22C55E]' : 'text-[#EF4444]'}`}>
            {(mode === 'avl' ? avlData?.isBalanced : bstData?.isValidBST) ? 'Valid' : 'Invalid'}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">
            {mode === 'avl' ? 'Total Rotations' : 'Record References'}
          </div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-[#E50914]">
            {mode === 'avl' ? avlData?.totalRotations ?? 0 : bstData?.recordRefCount ?? 0}
          </div>
        </div>
      </div>

      {/* BST Traversal Controls */}
      {mode === 'bst' && bstData && (
        <div className="space-y-3">
          <div className="flex flex-wrap items-center justify-between gap-3">
            <div className="flex items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
              {(['inorder', 'preorder', 'postorder'] as const).map((tm) => (
                <button
                  key={tm}
                  onClick={() => {
                    setTraversalMode(tm);
                    setStepIdx(-1);
                  }}
                  className={`px-3 py-1.5 text-xs font-semibold capitalize rounded-md transition-colors cursor-pointer ${
                    traversalMode === tm
                      ? 'bg-[#E50914] text-white'
                      : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white'
                  }`}
                >
                  {tm}
                </button>
              ))}
            </div>
            <div className="flex items-center gap-2">
              <button
                onClick={runStepper}
                className="inline-flex items-center gap-1.5 px-3 py-1.5 text-xs font-semibold rounded-md bg-neutral-900 dark:bg-white text-white dark:text-neutral-900 hover:opacity-90 cursor-pointer"
              >
                <Play className="w-3.5 h-3.5" />
                Animate Traversal
              </button>
              {stepIdx >= 0 && (
                <button
                  onClick={() => setStepIdx(-1)}
                  className="inline-flex items-center gap-1 px-2.5 py-1.5 text-xs font-medium rounded-md border border-neutral-300 dark:border-white/15 text-neutral-600 dark:text-[#A3A3A3] cursor-pointer"
                >
                  <RotateCcw className="w-3.5 h-3.5" />
                  Reset
                </button>
              )}
            </div>
          </div>

          <div className="flex flex-wrap gap-1.5 p-3 rounded-lg bg-neutral-50 dark:bg-[#111111] border border-neutral-200 dark:border-white/8 text-xs font-mono">
            {activeSequence.map((label, i) => (
              <button
                key={`${label}-${i}`}
                onClick={() => setStepIdx(i)}
                className={`px-2 py-1 rounded transition-colors cursor-pointer ${
                  i === stepIdx
                    ? 'bg-[#E50914] text-white font-semibold'
                    : i < stepIdx
                      ? 'text-neutral-900 dark:text-white bg-neutral-200 dark:bg-white/10'
                      : 'text-neutral-500 dark:text-[#A3A3A3]'
                }`}
              >
                {i + 1}. {label}
              </button>
            ))}
          </div>
        </div>
      )}

      {/* Interactive SVG Tree Canvas */}
      <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-neutral-50 dark:bg-[#111111] overflow-x-auto shelf-scroll">
        {layout.nodes.length === 0 ? (
          <div className="py-16 text-center text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Tree is empty. Add contacts or documents to see live nodes.
          </div>
        ) : (
          <svg
            width={layout.width}
            height={layout.height}
            viewBox={`0 0 ${layout.width} ${layout.height}`}
            className="mx-auto block"
          >
            {/* Edges */}
            {layout.nodes.map((pn) =>
              pn.parentX !== undefined && pn.parentY !== undefined ? (
                <line
                  key={`edge-${pn.node.key}`}
                  x1={pn.parentX}
                  y1={pn.parentY}
                  x2={pn.x}
                  y2={pn.y}
                  stroke="rgba(163,163,163,0.35)"
                  strokeWidth="1.5"
                />
              ) : null
            )}

            {/* Nodes */}
            {layout.nodes.map((pn) => {
              const isSelected = selectedNode?.key === pn.node.key;
              const isTraversalActive = activeLabel !== null && pn.node.label === activeLabel;
              const shortLabel =
                pn.node.label.length > 13 ? `${pn.node.label.slice(0, 12)}…` : pn.node.label;
              const bf = pn.node.balanceFactor ?? 0;
              return (
                <g
                  key={pn.node.key}
                  transform={`translate(${pn.x}, ${pn.y})`}
                  className="cursor-pointer"
                  onClick={() => setSelectedNode(pn.node)}
                >
                  <rect
                    x={-56}
                    y={-22}
                    width={112}
                    height={mode === 'avl' ? 46 : 38}
                    rx={8}
                    fill={isTraversalActive || isSelected ? '#E50914' : '#1E1E1E'}
                    stroke={
                      isTraversalActive || isSelected
                        ? '#FF4D57'
                        : pn.node.duplicateCount > 1
                          ? '#F59E0B'
                          : 'rgba(255,255,255,0.16)'
                    }
                    strokeWidth={isTraversalActive || isSelected ? 2 : 1}
                  />
                  <text
                    textAnchor="middle"
                    y={-3}
                    fill="#F5F5F5"
                    fontSize="11"
                    fontWeight="600"
                    fontFamily="Plus Jakarta Sans, sans-serif"
                  >
                    {shortLabel}
                  </text>
                  <text
                    textAnchor="middle"
                    y={mode === 'avl' ? 14 : 11}
                    fill={isTraversalActive || isSelected ? '#FEE2E2' : '#A3A3A3'}
                    fontSize="9.5"
                    fontFamily="JetBrains Mono, monospace"
                  >
                    {mode === 'avl'
                      ? `h:${pn.node.height} bf:${bf >= 0 ? `+${bf}` : bf}${pn.node.duplicateCount > 1 ? ` ×${pn.node.duplicateCount}` : ''}`
                      : `${pn.node.ids.length} rec`}
                  </text>
                </g>
              );
            })}
          </svg>
        )}
      </div>

      {/* Selected Node Inspector */}
      {selectedNode && (
        <div className="p-4 rounded-lg border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] flex flex-wrap items-center justify-between gap-4">
          <div>
            <div className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              {selectedNode.label}
            </div>
            <div className="text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono">
              Normalized key: {selectedNode.key}
              {mode === 'avl' && ` · height ${selectedNode.height} · balance ${selectedNode.balanceFactor}`}
            </div>
          </div>
          <div className="flex flex-wrap items-center gap-2">
            {selectedNode.ids.map((id) => (
              <button
                key={id}
                onClick={() => onSelectId(id)}
                className="px-3 py-1.5 text-xs font-mono font-medium rounded-md border border-[#E50914]/40 text-[#E50914] hover:bg-[#E50914] hover:text-white transition-colors cursor-pointer"
              >
                Open {id}
              </button>
            ))}
          </div>
        </div>
      )}

      {/* AVL Rotation Log */}
      {mode === 'avl' && avlData && (
        <div>
          <h4 className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5] mb-2.5">
            Recent AVL Rotations Performed by C++ Backend
          </h4>
          {avlData.recentRotations.length === 0 ? (
            <p className="text-xs text-neutral-500 dark:text-[#A3A3A3]">No rotations recorded yet.</p>
          ) : (
            <div className="flex flex-wrap gap-2">
              {avlData.recentRotations.slice(0, 12).map((r, i) => (
                <div
                  key={`${r.type}-${r.nodeKey}-${i}`}
                  className="px-3 py-1.5 rounded-md border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] text-xs font-mono text-neutral-700 dark:text-neutral-300"
                >
                  <span className="font-semibold text-[#E50914]">{r.type}</span> · {r.operation} · {r.nodeKey}
                </div>
              ))}
            </div>
          )}
        </div>
      )}
    </div>
  );
}
