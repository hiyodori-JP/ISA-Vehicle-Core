# ISA Vehicle Core

Arma Reforger の航空機と艦船で共有する処理をまとめた独立MODです。識別子は `ISA_VehicleCore`、GUID は `6D7A1B4D9EC018E2` です。

```text
機体MOD → ISA Flight Core ─┐
                           ├→ ISA Vehicle Core → Arma Reforger
艦船MOD → ISA Naval Core  ─┘
```

Workbench のアドオン検索先に本MODのフォルダーを登録し、使用するCoreの `addon.gproj` を開きます。Flight Core と Naval Core は個別に起動できます。個別の機体・艦船MODは対応するCore経由で本MODを読み込みます。

## PRの提出先

航空機にも艦船にも同じ意味で使える処理は Vehicle Core に提案してください。最初の利用先が一方だけでも構いません。飛行や航行に特有の標準動作と完成した計器は各Coreで提供し、個別MODには設定、素材、固有の差分を置きます。

| Vehicle Core に含める処理 | Flight Core・Naval Core で決めること |
|---|---|
| 空席・搭乗者・ローカル操作の判定、乗降処理 | 搭乗制限、座席の役割、甲板上の扱い |
| 線・矩形・文字の再利用、投影した操作点の選択、キーリピート | 画面構成、操作の意味、視点や座席ごとの制限 |
| 音声信号の更新、再生停止、灯火と可動部の制御 | 音源、点灯条件、各部の動きと設定 |
| 送信間隔、位置予測、角度補間、座標計算 | 同期する状態、権限、通信形式、補正距離 |
| 電源の3段階判定、残量と段階判定、海面・降雨の取得 | 給電条件、各系統の挙動、しきい値、環境の影響 |

たとえば後席に表示を追加する場合、文字描画の共通修正は Vehicle Core、標準の飛行計器ページは Flight Core、後席の画面位置は機体MODに入れます。複数の層に変更が及ぶPRには、各層の変更点と組み合わせて確認した構成を記載してください。

## 拡張と確認

- 本MODはゲーム本体だけに依存します。上位MODのクラス名、GUID、機種・艦名による分岐は持ち込みません。
- 乗降の拡張は `modded class ISA_VC_SeatRules` に実装します。担当外の対象は `super` に委譲し、他のMODと通常車両の動作を維持します。
- Workbench の Resource Manager で `ISA Vehicle Core local checks` を実行し、ログの `VC_TEST` で失敗数を確認できます。コマンドラインでは `-wbModule=ResourceManager -plugin=ISA_VC_Checks` を使用します。
- 共通処理を変更したら単体、各Coreとの組み合わせ、両Core併用で確認してください。乗降や同期の変更はゲーム内でも単独搭乗、複数人、途中参加、通常車両への影響を確認します。

## コードの出所

ISA Flight Core から移したコードには元の [GPL-2.0](LICENSE) が適用されます。ISA Naval Core 由来のコードについては公開前に配布条件を確認してください。
